#pragma once
#include "../Config.h"

namespace SFXCTL_Pathfinder {

    enum Address { PICK_BRANCH = 0x0082FE00, RANDOM_SEED = 0x00830E30, CURRENT_PROJECT = 0x009C2964, SOUND_STATES = 0x00911FE8 };
    enum Layout  { PATH_PROJECT_MAP = 0x018, PATH_MAP_MAGIC = 0x50464478, SOUND_PAUSED_STATES = 0x0003483B };
    enum Nodes   { VANILLA_NODES = 3681, REPLACED_ENTRY = 286, REPLACED_FIRST = 287, REPLACED_LAST = 305, NO_NODE = -1, NO_LAYER = -1 };
    enum Samples { HEAD_SAMPLE = 0x0000, FIRST_SPECIAL_SAMPLE = 0xFFF0, FIRE_SAMPLE = 0xFFFD, RANDOM_SAMPLE = 0xFFFE, ROUTER_SAMPLE = 0xFFFF };
    enum Limits  { THEMES = 4, TRACKS = 2 * THEMES, MOST_NODES = 8192, MOST_ENDING = 16, MOST_WALK = 1024 };

    struct Branch {
        signed char low;
        signed char high;
        short       next;
    };

    struct Stinger {
        int         part;
        const bool* on;
    };

    typedef void (__cdecl* RandomSeedFunction)(int seed);

    const BYTE    kPickBranchCode[]         = { 0x55, 0x8B, 0xEC, 0x8B, 0x45, 0x08 };
    const BYTE    kRandomSeedCode[]         = { 0x55, 0x8B, 0xEC, 0x8B, 0x4D, 0x08 };
    const int     kThemeStarts[THEMES + 1]  = { 0, 427, 755, 1127, 1487 };
    const int     kChaseHeads[THEMES]       = { 0, 427, 755, 1127 };
    const int     kClosingInHeads[THEMES]   = { 106, 535, 828, 1193 };
    const int     kCooldownHeads[THEMES]    = { 306, 663, 991, 1399 };
    const int     kPullingAwayHeads[THEMES] = { 213, 613, 889, 1293 };
    const int     kEndingHeads[2][THEMES]   = { { 415, 743, 1116, 1475 }, { 421, 749, 1121, 1481 } };
    const Stinger kStingers[]               = {
        { 383, &Config::gSettings.UnusedBustedTheme },   { 705, &Config::gSettings.UnusedBustedTheme },
        { 393, &Config::gSettings.UnusedCooldownTheme }, { 399, &Config::gSettings.UnusedCooldownTheme },
        { 717, &Config::gSettings.UnusedCooldownTheme }, { 727, &Config::gSettings.UnusedCooldownTheme }
    };

    DWORD       gPickBranchBack             = PICK_BRANCH + sizeof(kPickBranchCode);
    const BYTE* gTrackMap                   = NULL;
    bool        gReplacing                  = false;
    bool        gRespotted                  = false;
    bool        gNearBust                   = false;
    int         gHeldIntensity              = -1;
    int         gTrackTheme                 = -1;
    int         gTrackSegment               = -1;
    int         gCooldownTheme              = -1;
    int         gCooldownSegment            = -1;
    int         gTrackStart[TRACKS]         = { NO_NODE, NO_NODE, NO_NODE, NO_NODE, NO_NODE, NO_NODE, NO_NODE, NO_NODE };
    int         gTrackLast[TRACKS]          = { NO_NODE, NO_NODE, NO_NODE, NO_NODE, NO_NODE, NO_NODE, NO_NODE, NO_NODE };
    int         gEnding[THEMES][MOST_ENDING];
    int         gEndingCount[THEMES];
    int         gEndingSwap[THEMES][2];
    short       gSegmentNode[MOST_NODES];
    short       gGameNode[MOST_NODES];
    signed char gNodeLayer[MOST_NODES];
    int         gWalkSeen[MOST_NODES];

    WORD   MapWord(const BYTE* map, DWORD at)         { return *(const WORD*)(map + at); }
    DWORD  MapDword(const BYTE* map, DWORD at)        { return *(const DWORD*)(map + at); }
    int    NodeCount(const BYTE* map)                 { return MapWord(map, 0x12); }
    DWORD  NodeAt(const BYTE* map, int node)          { return (DWORD)MapWord(map, MapDword(map, 0x14) + 2 * node) * 4; }
    int    SegmentOf(const BYTE* map, int node)       { return (node >= 0 && node < NodeCount(map)) ? MapWord(map, NodeAt(map, node)) : NO_NODE; }
    int    BranchCount(const BYTE* map, int node)     { return (int)((MapDword(map, NodeAt(map, node) + 4) >> 12) & 0x1F); }
    Branch BranchOf(const BYTE* map, int node, int i) { return *(const Branch*)(map + NodeAt(map, node) + 16 + 4 * i); }
    bool   HasAudio(int segment)                      { return segment > 0 && segment < FIRST_SPECIAL_SAMPLE; }
    int    MidValue(Branch branch)                    { return (((branch.low < 0) ? 0 : branch.low) + branch.high) / 2; }
    bool   IsVanilla(int node)                        { return node >= 0 && node < VANILLA_NODES; }
    bool   ThemeOn(int theme)                         { return theme < 0 || theme >= Config::RESTORED_THEMES || Config::gSettings.UnusedTheme[theme]; }
    bool   GamePaused()                               { return (Hook::Read<DWORD>((const void*)SOUND_STATES, 0) & SOUND_PAUSED_STATES) != 0; }

    void RestartTrack() {
        gTrackSegment = -1;
        gCooldownSegment = -1;
        gRespotted = false;
        gNearBust = false;
    }

    int PartOf(const BYTE* map, int node, int firstNone) {
        int segment = SegmentOf(map, node);
        if (segment == HEAD_SAMPLE)
            return node;
        return (segment == NO_NODE || segment >= firstNone) ? NO_NODE : MapWord(map, NodeAt(map, node) + 8);
    }

    int PlayingPart(const BYTE* map, int node) {
        return PartOf(map, node, ROUTER_SAMPLE);
    }

    int PickedBranch(const BYTE* map, int node, int value) {
        for (int i = 0; i < BranchCount(map, node); ++i)
            if (value >= BranchOf(map, node, i).low && value <= BranchOf(map, node, i).high)
                return i;
        return -1;
    }

    int FirstBranch(const BYTE* map, int node, bool toInsert) {
        for (int i = 0; i < BranchCount(map, node); ++i)
            if (toInsert ? BranchOf(map, node, i).next >= VANILLA_NODES : IsVanilla(BranchOf(map, node, i).next))
                return BranchOf(map, node, i).next;
        return NO_NODE;
    }

    int ThemeOfNode(int node) {
        for (int theme = 0; theme < THEMES; ++theme)
            if (node >= kThemeStarts[theme] && node < kThemeStarts[theme + 1])
                return theme;
        return -1;
    }

    int ThemeOfPart(int part, const int* heads) {
        for (int theme = 0; theme < THEMES; ++theme)
            if (part == heads[theme])
                return theme;
        return -1;
    }

    int TrackOfPart(int part) {
        int theme = ThemeOfPart(part, kCooldownHeads);
        if (theme >= 0)
            return THEMES + theme;

        theme = ThemeOfPart(part, kChaseHeads);
        return (theme >= 0) ? theme : ThemeOfPart(part, kPullingAwayHeads);
    }

    bool TrackActive() {
        for (int theme = 0; theme < THEMES; ++theme)
            if (gTrackStart[theme] != NO_NODE)
                return true;
        return false;
    }

    bool InTrack(int track, int segment) {
        return HasAudio(segment) && segment >= gTrackStart[track] && segment <= gTrackLast[track];
    }

    int HeadSegment(const BYTE* map, int head, int branch) {
        if (SegmentOf(map, head) != HEAD_SAMPLE || branch >= BranchCount(map, head))
            return NO_NODE;

        int segment = SegmentOf(map, BranchOf(map, head, branch).next);
        return (HasAudio(segment) && segment < MOST_NODES) ? segment : NO_NODE;
    }

    bool GameAudio(int node) {
        int segment = SegmentOf(gTrackMap, node);
        return HasAudio(segment) && segment < MOST_NODES && gGameNode[segment] != NO_NODE;
    }

    bool ClosingIn(const BYTE* map, int node) {
        return ThemeOfPart(PlayingPart(map, node), kClosingInHeads) >= 0;
    }

    bool TrackPlays(int theme, int node) {
        if (node == NO_NODE)
            return false;
        if (node >= VANILLA_NODES && !GameAudio(node))
            return ThemeOn(theme);
        return !(gReplacing && node >= REPLACED_FIRST && node <= REPLACED_LAST) || !ThemeOn(theme);
    }

    int ReplacementOf(const BYTE* map, int theme, int node) {
        return (node == REPLACED_FIRST && gReplacing && ThemeOn(theme)) ? FirstBranch(map, REPLACED_ENTRY, true) : node;
    }

    bool RestoredPickOn(const BYTE* map, int game) {
        int part = PartOf(map, game, FIRST_SPECIAL_SAMPLE);
        for (int i = 0; i < Hook::CountOf(kStingers); ++i)
            if (kStingers[i].part == part)
                return *kStingers[i].on;
        return ThemeOn(ThemeOfNode(game));
    }

    int KeptTarget(const BYTE* map, int node, int value, int next) {
        int count = BranchCount(map, node);
        int picked = PickedBranch(map, node, value);
        if (picked < 0 || BranchOf(map, node, picked).next != next)
            for (picked = 0; picked < count && BranchOf(map, node, picked).next != next; ++picked) {}

        for (int i = picked + 1; i < count; ++i) {
            Branch taken = BranchOf(map, node, picked);
            Branch kept = BranchOf(map, node, i);
            if (kept.low == taken.low && kept.high == taken.high && IsVanilla(kept.next))
                return kept.next;
        }
        return NO_NODE;
    }

    void WalkLayer(const BYTE* map, int node, int value, int stamp) {
        for (int step = 0; step < MOST_WALK; ++step) {
            int picked = PickedBranch(map, node, value);
            if (picked < 0)
                return;

            node = BranchOf(map, node, picked).next;
            if ((TrackOfPart(PlayingPart(map, node)) < 0 && !ClosingIn(map, node)) || gWalkSeen[node] == stamp)
                return;

            gWalkSeen[node] = stamp;
            if (HasAudio(SegmentOf(map, node)) && gNodeLayer[node] == NO_LAYER)
                gNodeLayer[node] = (signed char)value;
        }
    }

    void DropTopLayer(const BYTE* map, int head, int stamp) {
        int count = BranchCount(map, head);
        if (SegmentOf(map, head) != HEAD_SAMPLE || count == 0)
            return;

        WalkLayer(map, head, MidValue(BranchOf(map, head, count - 1)), stamp);
        for (int node = 0; node < VANILLA_NODES; ++node) {
            int segment = SegmentOf(map, node);
            if (gWalkSeen[node] == stamp && HasAudio(segment) && segment < MOST_NODES)
                gSegmentNode[segment] = NO_NODE;
        }
    }

    int WalkEnding(const BYTE* map, int head, int theme) {
        int swap = NO_NODE;
        int node = head;
        for (int step = 0; SegmentOf(map, head) == HEAD_SAMPLE && step < MOST_ENDING * 2 && BranchCount(map, node) > 0; ++step) {
            node = BranchOf(map, node, 0).next;
            int segment = SegmentOf(map, node);
            if (PlayingPart(map, node) != head || (segment == FIRE_SAMPLE && step > 0))
                break;

            if (segment == FIRE_SAMPLE)
                swap = node;
            else if (HasAudio(segment) && gEndingCount[theme] < MOST_ENDING)
                gEnding[theme][gEndingCount[theme]++] = node;
        }
        return swap;
    }

    void FindTracks(const BYTE* map) {
        int nodes = NodeCount(map);
        int stamp = 0;
        gTrackMap = map;
        for (int track = 0; track < TRACKS; ++track)
            gTrackStart[track] = gTrackLast[track] = NO_NODE;
        if (MapDword(map, 0) != PATH_MAP_MAGIC || nodes > MOST_NODES)
            return;

        memset(gSegmentNode, 0xFF, sizeof(gSegmentNode));
        memset(gGameNode, 0xFF, sizeof(gGameNode));
        memset(gNodeLayer, 0xFF, sizeof(gNodeLayer));
        memset(gWalkSeen, 0, sizeof(gWalkSeen));
        gReplacing = REPLACED_ENTRY < nodes && FirstBranch(map, REPLACED_ENTRY, true) != NO_NODE;

        for (int node = 0; node < nodes; ++node) {
            int segment = SegmentOf(map, node);
            if (!HasAudio(segment) || segment >= MOST_NODES)
                continue;

            if (IsVanilla(node) && gGameNode[segment] == NO_NODE)
                gGameNode[segment] = (short)node;
            if (gSegmentNode[segment] == NO_NODE && TrackOfPart(PlayingPart(map, node)) >= 0)
                gSegmentNode[segment] = (short)node;
        }

        for (int segment = 0; segment < MOST_NODES; ++segment) {
            int track = (gSegmentNode[segment] != NO_NODE) ? TrackOfPart(PlayingPart(map, gSegmentNode[segment])) : -1;
            if (track < 0)
                gSegmentNode[segment] = NO_NODE;
            else if (segment > gTrackLast[track])
                gTrackLast[track] = segment;
        }

        for (int theme = 0; theme < THEMES; ++theme) {
            int heads[4] = { kChaseHeads[theme], kPullingAwayHeads[theme], kCooldownHeads[theme], kClosingInHeads[theme] };
            gEndingCount[theme] = 0;
            gEndingSwap[theme][0] = WalkEnding(map, kEndingHeads[0][theme], theme);
            gEndingSwap[theme][1] = WalkEnding(map, kEndingHeads[1][theme], theme);
            if (gEndingSwap[theme][0] == NO_NODE || gEndingSwap[theme][1] == NO_NODE)
                gEndingCount[theme] = 0;

            for (int h = 0; h < Hook::CountOf(heads); ++h)
                for (int b = 0; SegmentOf(map, heads[h]) == HEAD_SAMPLE && b < BranchCount(map, heads[h]); ++b)
                    WalkLayer(map, heads[h], MidValue(BranchOf(map, heads[h], b)), ++stamp);
            DropTopLayer(map, kClosingInHeads[theme], ++stamp);

            int start = HeadSegment(map, kChaseHeads[theme], 0);
            if (start != NO_NODE && gSegmentNode[start] != NO_NODE && start <= gTrackLast[theme])
                gTrackStart[theme] = start;

            gTrackStart[THEMES + theme] = HeadSegment(map, kCooldownHeads[theme], 0);
            for (int b = 0; HeadSegment(map, kCooldownHeads[theme], b) != NO_NODE; ++b)
                gSegmentNode[HeadSegment(map, kCooldownHeads[theme], b)] = NO_NODE;
        }

        for (int node = VANILLA_NODES; node < nodes; ++node) {
            int game = GameAudio(node) ? gGameNode[SegmentOf(map, node)] : NO_NODE;
            if (game != NO_NODE && ClosingIn(map, game))
                gNodeLayer[node] = gNodeLayer[game];
        }
    }

    int EndingPick(int theme, int node) {
        if (gEndingCount[theme] > 0 && (node == gEndingSwap[theme][0] || node == gEndingSwap[theme][1]))
            return gEnding[theme][0];
        for (int i = 0; i + 1 < gEndingCount[theme]; ++i)
            if (gEnding[theme][i] == node)
                return gEnding[theme][i + 1];
        return NO_NODE;
    }

    int NextTrackNode(int track, int segment) {
        for (int guard = gTrackStart[track]; guard <= gTrackLast[track]; ++guard) {
            segment = (segment >= gTrackLast[track]) ? gTrackStart[track] : segment + 1;
            if (TrackPlays(track % THEMES, gSegmentNode[segment]))
                return gSegmentNode[segment];
        }
        return NO_NODE;
    }

    __declspec(naked) int __cdecl GamePickBranch(int, int, int) {
        __asm {
            push ebp
            mov  ebp, esp
            mov  eax, dword ptr [ebp + 8]
            jmp  dword ptr [gPickBranchBack]
        }
    }

    int GamePick(const BYTE* map, int node, int value, int flag, bool paused) {
        int next = GamePickBranch(node, value, flag);
        if (next >= VANILLA_NODES && node < VANILLA_NODES && (paused || !ThemeOn(ThemeOfNode(node)))) {
            int kept = KeptTarget(map, node, value, next);
            if (kept != NO_NODE)
                next = kept;
        } else if (next >= VANILLA_NODES && node >= VANILLA_NODES && SegmentOf(map, node) == RANDOM_SAMPLE) {
            int game = FirstBranch(map, node, false);
            if (game != NO_NODE && !RestoredPickOn(map, game))
                next = game;
        }
        return next;
    }

    int PausedPick(const BYTE* map, int node, int value, int flag) {
        bool layered = HasAudio(SegmentOf(map, node)) && gNodeLayer[node] != NO_LAYER;
        return GamePick(map, node, layered ? gNodeLayer[node] : value, flag, true);
    }

    int CooldownPick(const BYTE* map, int theme, int node, int value, int flag) {
        int track = THEMES + theme;
        int segment = SegmentOf(map, node);
        if (!InTrack(track, segment))
            return GamePick(map, node, value, flag, false);

        if (gSegmentNode[segment] == NO_NODE)
            segment = (gCooldownTheme == theme && gCooldownSegment >= 0) ? gCooldownSegment : gTrackStart[track];

        int next = NextTrackNode(track, segment);
        if (next == NO_NODE)
            return GamePick(map, node, value, flag, false);

        gCooldownTheme = theme;
        gCooldownSegment = SegmentOf(map, next);
        return next;
    }

    bool StartsLayer(const BYTE* map, int theme, int segment) {
        int heads[2] = { kChaseHeads[theme], kPullingAwayHeads[theme] };
        for (int h = 0; h < Hook::CountOf(heads); ++h)
            for (int b = 0; b < BranchCount(map, heads[h]); ++b)
                if (HeadSegment(map, heads[h], b) == segment)
                    return true;
        return false;
    }

    int NextLayerNode(const BYTE* map, int theme, int segment) {
        for (int next = segment + 1; next <= gTrackLast[theme]; ++next)
            if (StartsLayer(map, theme, next) && TrackPlays(theme, gSegmentNode[next]))
                return gSegmentNode[next];
        return gSegmentNode[gTrackStart[theme]];
    }

    int TrackPick(const BYTE* map, int theme, int node, int value, int flag) {
        int segment = SegmentOf(map, node);
        int next = NO_NODE;
        bool respotted = gRespotted;
        bool nearBust = gNearBust;
        gRespotted = false;
        gNearBust = false;
        if (segment == HEAD_SAMPLE) {
            int resume = NO_NODE;
            if (gTrackTheme == theme && gTrackSegment >= 0)
                resume = nearBust ? NextLayerNode(map, theme, gTrackSegment) : NextTrackNode(theme, gTrackSegment);
            if (respotted)
                resume = ReplacementOf(map, theme, GamePick(map, node, value, flag, false));
            next = (TrackPlays(theme, resume) && InTrack(theme, SegmentOf(map, resume))) ? resume : gSegmentNode[gTrackStart[theme]];
        } else if (InTrack(theme, segment)) {
            next = NextTrackNode(theme, segment);
        }

        if (next == NO_NODE)
            return GamePick(map, node, value, flag, false);

        gTrackTheme = theme;
        gTrackSegment = SegmentOf(map, next);
        return next;
    }

    int __cdecl PickBranchHook(int node, int value, int flag) {
        const BYTE* map = Hook::Read<const BYTE*>(Hook::Read<BYTE*>((const void*)CURRENT_PROJECT, 0), PATH_PROJECT_MAP);
        if (map == NULL)
            return GamePickBranch(node, value, flag);

        bool paused = GamePaused();
        if (!paused)
            gHeldIntensity = value;
        else if (gHeldIntensity >= 0)
            value = gHeldIntensity;
        if (map != gTrackMap)
            FindTracks(map);

        int part = PlayingPart(map, node);
        int track = TrackOfPart(part);
        if (track >= THEMES)
            gRespotted = true;
        else if (ThemeOfPart(part, kClosingInHeads) >= 0)
            gNearBust = true;

        int ending = (ThemeOfPart(part, kEndingHeads[0]) >= 0) ? ThemeOfPart(part, kEndingHeads[0]) : ThemeOfPart(part, kEndingHeads[1]);
        int next = (ending >= 0) ? EndingPick(ending, node) : NO_NODE;
        if (next != NO_NODE)
            return next;
        if (track < 0 || gTrackStart[track] == NO_NODE)
            return GamePick(map, node, value, flag, paused);
        if (paused)
            return PausedPick(map, node, value, flag);
        return (track < THEMES) ? TrackPick(map, track, node, value, flag) : CooldownPick(map, track - THEMES, node, value, flag);
    }

    void Init() {
        LARGE_INTEGER counter;
        Hook::Branch(PICK_BRANCH, kPickBranchCode, sizeof(kPickBranchCode), Hook::OPCODE_JUMP, (const void*)&PickBranchHook, true);
        if (!Hook::Matches(RANDOM_SEED, kRandomSeedCode, sizeof(kRandomSeedCode)))
            return;

        QueryPerformanceCounter(&counter);
        ((RandomSeedFunction)RANDOM_SEED)((int)(counter.LowPart ^ (DWORD)counter.HighPart ^ GetTickCount() ^ (GetCurrentProcessId() << 16)));
    }

}
