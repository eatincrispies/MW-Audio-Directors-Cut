#include "SFXCTL_Pathfinder.hpp"
#include "../Config.hpp"
#include "../Memory.hpp"
#include <string.h>

namespace {

    #define PICK_BRANCH                      0x0082FE00
    #define RANDOM_SEED                      0x00830E30
    #define CURRENT_PROJECT                  0x009C2964
    #define SOUND_STATES                     0x00911FE8
    #define SOUND_PAUSED_STATES              0x0003483B
    #define VANILLA_NODES                    3681

    #define MAP_NODE_COUNT                   0x12
    #define MAP_NODE_TABLE                   0x14
    #define NODE_FLAGS                       0x04
    #define NODE_PARENT                      0x08
    #define NODE_SIZE                        16
    #define BRANCH_SIZE                      4
    #define BRANCH_COUNT_SHIFT               12
    #define BRANCH_COUNT_MASK                0x1F

    #define HEAD_SAMPLE                      0x0000
    #define FIRST_SPECIAL_SAMPLE             0xFFF0
    #define FIRE_SAMPLE                      0xFFFD
    #define RANDOM_SAMPLE                    0xFFFE
    #define ROUTER_SAMPLE                    0xFFFF

    #define THEMES                           4
    #define MOST_ENDING                      16
    #define MOST_NODES                       8192
    #define MOST_SEGMENTS                    8192
    #define MOST_WALK                        1024
    #define NO_LAYER                         (-1)

    #define NODE_COUNT(map)                  ((int)MAP_WORD(map, MAP_NODE_COUNT))
    #define NODE_AT(map, node)               ((DWORD)MAP_WORD(map, MAP_DWORD(map, MAP_NODE_TABLE) + 2 * (node)) * 4)
    #define BRANCH_COUNT(map, at)            ((int)((MAP_DWORD(map, (at) + NODE_FLAGS) >> BRANCH_COUNT_SHIFT) & BRANCH_COUNT_MASK))
    #define BRANCH_AT(map, at, index)        (*(const Branch*)((map) + (at) + NODE_SIZE + BRANCH_SIZE * (index)))
    #define HAS_AUDIO(segment)               ((segment) > 0 && (segment) < FIRST_SPECIAL_SAMPLE)
    #define IS_VANILLA(node)                 ((node) >= 0 && (node) < VANILLA_NODES)

    const BYTE kPickBranchCode[]             = { 0x55, 0x8B, 0xEC, 0x8B, 0x45, 0x08 };
    const BYTE kRandomSeedCode[]             = { 0x55, 0x8B, 0xEC, 0x8B, 0x4D, 0x08 };

    const int kThemeStarts[THEMES + 1]       = { 0, 427, 755, 1127, 1487 };
    const int kChaseHeads[THEMES]            = { 0, 427, 755, 1127 };
    const int kClosingInHeads[THEMES]        = { 106, 535, 828, 1193 };
    const int kPullingAwayHeads[THEMES]      = { 213, 613, 889, 1293 };
    const int kChaseEndingHeads[THEMES]      = { 415, 743, 1116, 1475 };
    const int kPullingAwayEndingHeads[THEMES] = { 421, 749, 1121, 1481 };

    struct Branch {
        signed char low;
        signed char high;
        short       next;
    };

    struct Stinger {
        int         part;
        const bool* on;
    };

    struct ReplacedRun {
        int entry;
        int first;
        int last;
    };

    const Stinger kStingers[] = {
        { 383, &Config::gSettings.UnusedBustedTheme },   { 705, &Config::gSettings.UnusedBustedTheme },
        { 393, &Config::gSettings.UnusedCooldownTheme }, { 399, &Config::gSettings.UnusedCooldownTheme },
        { 717, &Config::gSettings.UnusedCooldownTheme }, { 727, &Config::gSettings.UnusedCooldownTheme }
    };

    const ReplacedRun kReplacedRuns[]        = { { 286, 287, 305 } };

    typedef void (__cdecl* RandomSeedFunction)(int seed);

    DWORD       gPickBranchBack              = PICK_BRANCH + sizeof(kPickBranchCode);
    const BYTE* gTrackMap                    = NULL;
    int         gHeldIntensity               = -1;
    int         gTrackTheme                  = -1;
    int         gTrackSegment                = -1;
    int         gTrackStart[THEMES]          = { NO_NODE, NO_NODE, NO_NODE, NO_NODE };
    int         gTrackLast[THEMES]           = { NO_NODE, NO_NODE, NO_NODE, NO_NODE };
    short       gSegmentNode[MOST_SEGMENTS];
    signed char gNodeLayer[MOST_NODES];
    bool        gReplaced[MOST_NODES];
    int         gWalkSeen[MOST_NODES];
    int         gEnding[THEMES][MOST_ENDING];
    int         gEndingCount[THEMES];
    int         gEndingSwap[THEMES][2];

    int __cdecl GamePickBranch(int node, int value, int flag);
    int SegmentOf(const BYTE* map, int node);
    int PartOf(const BYTE* map, int node, WORD firstNone);
    int PickedBranch(const BYTE* map, DWORD at, int value);
    int FirstBranch(const BYTE* map, int node, bool toInsert);
    int ThemeOfPart(int part, const int* heads);

    int ThemeOf(int node) {
        for (int theme = 0; theme < THEMES; ++theme)
            if (node >= kThemeStarts[theme] && node < kThemeStarts[theme + 1]) return theme;
        return -1;
    }

    bool ThemeOn(int theme) {
        return theme < 0 || theme >= RESTORED_THEMES || Config::gSettings.UnusedTheme[theme];
    }

    int TrackTheme(int part) {
        int theme = ThemeOfPart(part, kChaseHeads);
        return (theme >= 0) ? theme : ThemeOfPart(part, kPullingAwayHeads);
    }

    bool TrackPlays(int theme, int node) {
        if (node == NO_NODE) return false;
        return (node >= VANILLA_NODES) ? ThemeOn(theme) : (!gReplaced[node] || !ThemeOn(theme));
    }

    bool RestoredPickOn(const BYTE* map, int game) {
        int part = PartOf(map, game, FIRST_SPECIAL_SAMPLE);
        for (int i = 0; i < COUNT_OF(kStingers); ++i)
            if (kStingers[i].part == part) return *kStingers[i].on;
        return ThemeOn(ThemeOf(game));
    }

    int KeptTarget(const BYTE* map, int node, int value, int next) {
        DWORD at = NODE_AT(map, node);
        int count = BRANCH_COUNT(map, at);
        int picked = PickedBranch(map, at, value);
        if (picked < 0 || BRANCH_AT(map, at, picked).next != next)
            for (picked = 0; picked < count && BRANCH_AT(map, at, picked).next != next; ++picked) {}
        for (int i = picked + 1; i < count; ++i) {
            Branch taken = BRANCH_AT(map, at, picked);
            Branch kept = BRANCH_AT(map, at, i);
            if (kept.low == taken.low && kept.high == taken.high && IS_VANILLA(kept.next)) return kept.next;
        }
        return NO_NODE;
    }

    void WalkLayer(const BYTE* map, int node, int value, int stamp) {
        for (int step = 0; step < MOST_WALK; ++step) {
            int picked = PickedBranch(map, NODE_AT(map, node), value);
            if (picked < 0) return;
            node = BRANCH_AT(map, NODE_AT(map, node), picked).next;
            if (node < 0 || node >= NODE_COUNT(map) || gWalkSeen[node] == stamp || TrackTheme(SFXCTL_Pathfinder::PlayingPart(map, node)) < 0) return;
            gWalkSeen[node] = stamp;
            int segment = SegmentOf(map, node);
            if (HAS_AUDIO(segment) && gNodeLayer[node] == NO_LAYER) gNodeLayer[node] = (signed char)value;
        }
    }

    int WalkEnding(const BYTE* map, int head, int theme) {
        int swap = NO_NODE;
        int node = head;
        if (head >= NODE_COUNT(map) || SegmentOf(map, head) != HEAD_SAMPLE) return NO_NODE;
        for (int step = 0; step < MOST_ENDING * 2 && BRANCH_COUNT(map, NODE_AT(map, node)) > 0; ++step) {
            node = BRANCH_AT(map, NODE_AT(map, node), 0).next;
            if (node < 0 || node >= NODE_COUNT(map) || SFXCTL_Pathfinder::PlayingPart(map, node) != head) break;
            int segment = SegmentOf(map, node);
            if (segment == FIRE_SAMPLE) {
                if (step > 0) break;
                swap = node;
            } else if (HAS_AUDIO(segment) && gEndingCount[theme] < MOST_ENDING) {
                gEnding[theme][gEndingCount[theme]++] = node;
            }
        }
        return swap;
    }

    void FindTracks(const BYTE* map) {
        int nodes = NODE_COUNT(map);
        int stamp = 0;
        gTrackMap = map;
        for (int theme = 0; theme < THEMES; ++theme) gTrackStart[theme] = gTrackLast[theme] = NO_NODE;
        if (MAP_DWORD(map, 0) != PATH_MAP_MAGIC || nodes > MOST_NODES) return;
        memset(gSegmentNode, 0xFF, sizeof(gSegmentNode));
        memset(gNodeLayer, 0xFF, sizeof(gNodeLayer));
        memset(gReplaced, 0, sizeof(gReplaced));
        memset(gWalkSeen, 0, sizeof(gWalkSeen));

        for (int run = 0; run < COUNT_OF(kReplacedRuns); ++run) {
            if (kReplacedRuns[run].entry >= nodes || FirstBranch(map, kReplacedRuns[run].entry, true) == NO_NODE) continue;
            for (int node = kReplacedRuns[run].first; node <= kReplacedRuns[run].last && node < nodes; ++node) gReplaced[node] = true;
        }

        for (int node = 0; node < nodes; ++node) {
            int segment = SegmentOf(map, node);
            if (!HAS_AUDIO(segment) || segment >= MOST_SEGMENTS || gSegmentNode[segment] != NO_NODE) continue;
            int part = SFXCTL_Pathfinder::PlayingPart(map, node);
            if (TrackTheme(part) >= 0 || ThemeOfPart(part, kClosingInHeads) >= 0) gSegmentNode[segment] = (short)node;
        }
        for (int segment = 0; segment < MOST_SEGMENTS; ++segment) {
            if (gSegmentNode[segment] == NO_NODE) continue;
            int theme = TrackTheme(SFXCTL_Pathfinder::PlayingPart(map, gSegmentNode[segment]));
            if (theme < 0) gSegmentNode[segment] = NO_NODE;
            else if (segment > gTrackLast[theme]) gTrackLast[theme] = segment;
        }

        for (int theme = 0; theme < THEMES; ++theme) {
            int heads[2] = { kChaseHeads[theme], kPullingAwayHeads[theme] };
            gEndingCount[theme] = 0;
            gEndingSwap[theme][0] = WalkEnding(map, kChaseEndingHeads[theme], theme);
            gEndingSwap[theme][1] = WalkEnding(map, kPullingAwayEndingHeads[theme], theme);
            if (gEndingSwap[theme][0] == NO_NODE || gEndingSwap[theme][1] == NO_NODE) gEndingCount[theme] = 0;
            for (int h = 0; h < 2; ++h) {
                if (heads[h] >= nodes || SegmentOf(map, heads[h]) != HEAD_SAMPLE) continue;
                DWORD at = NODE_AT(map, heads[h]);
                for (int b = 0; b < BRANCH_COUNT(map, at); ++b) {
                    Branch branch = BRANCH_AT(map, at, b);
                    WalkLayer(map, heads[h], (((branch.low < 0) ? 0 : branch.low) + branch.high) / 2, ++stamp);
                }
            }
            if (heads[0] >= nodes || SegmentOf(map, heads[0]) != HEAD_SAMPLE || BRANCH_COUNT(map, NODE_AT(map, heads[0])) == 0) continue;
            int start = SegmentOf(map, BRANCH_AT(map, NODE_AT(map, heads[0]), 0).next);
            if (HAS_AUDIO(start) && start < MOST_SEGMENTS && gSegmentNode[start] != NO_NODE && start <= gTrackLast[theme]) gTrackStart[theme] = start;
        }
    }

    int EndingPick(int theme, int node) {
        if (gEndingCount[theme] > 0 && (node == gEndingSwap[theme][0] || node == gEndingSwap[theme][1])) return gEnding[theme][0];
        for (int i = 0; i + 1 < gEndingCount[theme]; ++i)
            if (gEnding[theme][i] == node) return gEnding[theme][i + 1];
        return NO_NODE;
    }

    int NextTrackNode(int theme, int segment) {
        for (int guard = gTrackStart[theme]; guard <= gTrackLast[theme]; ++guard) {
            segment = (segment >= gTrackLast[theme]) ? gTrackStart[theme] : segment + 1;
            if (TrackPlays(theme, gSegmentNode[segment])) return gSegmentNode[segment];
        }
        return NO_NODE;
    }

    int GamePick(const BYTE* map, int node, int value, int flag, bool paused) {
        int next = GamePickBranch(node, value, flag);
        if (next >= VANILLA_NODES && node < VANILLA_NODES && (paused || !ThemeOn(ThemeOf(node)))) {
            int kept = KeptTarget(map, node, value, next);
            if (kept != NO_NODE) next = kept;
        } else if (next >= VANILLA_NODES && node >= VANILLA_NODES && SegmentOf(map, node) == RANDOM_SAMPLE) {
            int game = FirstBranch(map, node, false);
            if (game != NO_NODE && !RestoredPickOn(map, game)) next = game;
        }
        return next;
    }

    int TrackPick(const BYTE* map, int theme, int node, int value, int flag, bool paused) {
        int segment = SegmentOf(map, node);
        int next = NO_NODE;
        if (paused) return GamePick(map, node, (HAS_AUDIO(segment) && gNodeLayer[node] != NO_LAYER) ? gNodeLayer[node] : value, flag, true);
        if (segment == HEAD_SAMPLE) {
            int resume = (gTrackTheme == theme && gTrackSegment >= 0) ? gSegmentNode[gTrackSegment] : NO_NODE;
            next = TrackPlays(theme, resume) ? resume : gSegmentNode[gTrackStart[theme]];
        } else if (HAS_AUDIO(segment) && segment >= gTrackStart[theme] && segment <= gTrackLast[theme]) {
            next = NextTrackNode(theme, segment);
        }
        if (next == NO_NODE) return GamePick(map, node, value, flag, false);
        gTrackTheme = theme;
        gTrackSegment = SegmentOf(map, next);
        return next;
    }

    int __cdecl PickBranchHook(int node, int value, int flag) {
        const BYTE* map = Memory::Read<const BYTE*>(Memory::Read<BYTE*>((const void*)CURRENT_PROJECT, 0), PATH_PROJECT_MAP);
        if (map == NULL) return GamePickBranch(node, value, flag);
        bool paused = SFXCTL_Pathfinder::GamePaused();
        if (!paused) gHeldIntensity = value;
        else if (gHeldIntensity >= 0) value = gHeldIntensity;
        if (map != gTrackMap) FindTracks(map);

        int part = SFXCTL_Pathfinder::PlayingPart(map, node);
        int ending = ThemeOfPart(part, kChaseEndingHeads);
        if (ending < 0) ending = ThemeOfPart(part, kPullingAwayEndingHeads);
        int next = (ending >= 0) ? EndingPick(ending, node) : NO_NODE;
        int theme = TrackTheme(part);
        if (next != NO_NODE) return next;
        if (theme >= 0 && gTrackStart[theme] != NO_NODE) return TrackPick(map, theme, node, value, flag, paused);
        return GamePick(map, node, value, flag, paused);
    }

    __declspec(naked) int __cdecl GamePickBranch(int, int, int) {
        __asm {
            push ebp
            mov  ebp, esp
            mov  eax, dword ptr [ebp + 8]
            jmp  dword ptr [gPickBranchBack]
        }
    }

}

namespace SFXCTL_Pathfinder {

    void Init() {
        LARGE_INTEGER counter;
        Memory::PatchBranch(PICK_BRANCH, kPickBranchCode, sizeof(kPickBranchCode), OPCODE_JUMP, (const void*)&PickBranchHook);
        if (!Memory::Matches(RANDOM_SEED, kRandomSeedCode, sizeof(kRandomSeedCode))) return;
        QueryPerformanceCounter(&counter);
        ((RandomSeedFunction)RANDOM_SEED)((int)(counter.LowPart ^ (DWORD)counter.HighPart ^ GetTickCount() ^ (GetCurrentProcessId() << 16)));
    }

    int PlayingPart(const BYTE* map, int node) {
        return PartOf(map, node, ROUTER_SAMPLE);
    }

    bool TrackActive() {
        for (int theme = 0; theme < THEMES; ++theme)
            if (gTrackStart[theme] != NO_NODE) return true;
        return false;
    }

    bool GamePaused() {
        return (Memory::Read<DWORD>((const void*)SOUND_STATES, 0) & SOUND_PAUSED_STATES) != 0;
    }

    void RestartTrack() {
        gTrackSegment = -1;
    }

}

namespace {

    int SegmentOf(const BYTE* map, int node) {
        return (node >= 0 && node < NODE_COUNT(map)) ? MAP_WORD(map, NODE_AT(map, node)) : NO_NODE;
    }

    int PartOf(const BYTE* map, int node, WORD firstNone) {
        if (node < 0 || node >= NODE_COUNT(map)) return NO_NODE;
        WORD sample = MAP_WORD(map, NODE_AT(map, node));
        if (sample == HEAD_SAMPLE) return node;
        return (sample >= firstNone) ? NO_NODE : MAP_WORD(map, NODE_AT(map, node) + NODE_PARENT);
    }

    int PickedBranch(const BYTE* map, DWORD at, int value) {
        for (int i = 0; i < BRANCH_COUNT(map, at); ++i)
            if (value >= BRANCH_AT(map, at, i).low && value <= BRANCH_AT(map, at, i).high) return i;
        return -1;
    }

    int FirstBranch(const BYTE* map, int node, bool toInsert) {
        DWORD at = NODE_AT(map, node);
        for (int i = 0; i < BRANCH_COUNT(map, at); ++i) {
            int next = BRANCH_AT(map, at, i).next;
            if (toInsert ? next >= VANILLA_NODES : IS_VANILLA(next)) return next;
        }
        return NO_NODE;
    }

    int ThemeOfPart(int part, const int* heads) {
        for (int theme = 0; theme < THEMES; ++theme)
            if (part == heads[theme]) return theme;
        return -1;
    }

}
