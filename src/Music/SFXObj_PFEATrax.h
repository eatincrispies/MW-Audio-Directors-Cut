#pragma once
#include "SFXCTL_Pathfinder.h"

namespace SFXObj_PFEATrax {

    using Hook::FE_DATABASE;
    using Hook::DATABASE_PROFILE;

    enum Address  { PLAYLIST_DEFAULTS_SITE = 0x005AB7BC, INITIALIZE_EATRAX_SITE = 0x004DF330, INTERACTIVE_STOP_SITE = 0x004DF258, MAX_SONGS = 0x008F42C4,
                    SONGS = 0x009123CC, SONGS_INSERT = 0x005AAC30, PATH_PROJECTS = 0x009C2954,
                    PATH_STOP = 0x00829310, PATH_TRACK_STATUS = 0x00829210, PATH_SET_NAMED_VALUE = 0x00829640, PATH_TRACK_OF = 0x0082CAA0 };
    enum Layout   { SONGS_FIRST = 0x004, SONGS_LAST = 0x008, PROFILE_PLAYLIST = 0x324, PREV_MUSIC_TYPE = 0x14C,
                    TRACK_NODE = 0x004, PATH_PROJECT_TRACKS = 0x040, PATH_PROJECT_COUNT = 4, PATH_TRACK_COUNT = 24, PLAYLIST_SLOTS = 30 };
    enum MapLayout { MAP_EVENT_COUNT = 0x0F, MAP_VARIABLE_COUNT = 0x11, MAP_EVENT_TABLE = 0x1C, MAP_VARIABLE_TABLE = 0x24, MAP_EVENT_ID = 12,
                    EVENT_ACTION_COUNT = 15, EVENT_FIRST_ACTION = 20, ACTION_SIZE = 12, VARIABLE_SIZE = 20, VARIABLE_NAME_SIZE = 16 };
    enum Action   { ACTION_TRACKS = 0x11000001, TEST_CONDITION = 1, TEST_BUILTIN_IS_CONSTANT = 0x0D, TEST_IF = 1, TEST_ELSE_IF = 2, BUILTIN_PART = 3 };
    enum Events   { SONG_END_JUMP_EVENT = 0x007B768A, PURSUIT_THEME_EVENT = 0x006E7283, MOST_SONG_HEADS = 64 };
    enum Status   { PLAY_OFF = 0, PLAY_MENU = 1, PLAY_RACE = 2, PLAY_ALL = 3, MUSIC_LICENSED = 0,
                    TRACK_QUEUEING = 2, TRACK_READY = 4, TRACK_PLAYING = 5, TRACK_FADING = 6 };

    struct SongInfo {
        const char* SongName;
        const char* Artist;
        const char* Album;
        const char* DefPlay;
        int         PathEvent;
    };

    struct JukeboxEntry {
        DWORD SongIndex;
        BYTE  Playability;
        BYTE  Padding[3];
    };

    typedef void  (__thiscall* SongsInsertMethod)(void* songs, SongInfo** where, unsigned int count, SongInfo* const* value);
    typedef int   (__cdecl* PathTrackFunction)(int track);
    typedef int   (__cdecl* PathSetNamedValueFunction)(int track, const char* name, int value);

    const char  kSongEndVariable[]           = "songend";
    const BYTE  kMaxSongsLoad[]              = { 0xA1, 0xC4, 0x42, 0x8F, 0x00 };
    const BYTE  kFEDatabaseLoad[]            = { 0xA1, 0x90, 0xCF, 0x91, 0x00 };

    SongInfo    gSongInfo[Config::MOST_SONGS];
    int         gVanillaSongs                = -1;
    DWORD       gPlaylistDefaultsBack        = PLAYLIST_DEFAULTS_SITE + sizeof(kMaxSongsLoad);
    DWORD       gInitializeEATraxBack        = INITIALIZE_EATRAX_SITE + sizeof(kFEDatabaseLoad);
    const BYTE* gSongMap                     = NULL;
    bool        gSongEndReady                = false;
    int         gSongHeads[MOST_SONG_HEADS];
    int         gSongHeadCount               = 0;

    BYTE Playable(const char* defPlay) {
        if (defPlay == NULL)
            return PLAY_OFF;
        if (strcmp(defPlay, "FE") == 0)
            return PLAY_MENU;
        if (strcmp(defPlay, "IG") == 0)
            return PLAY_RACE;
        return (BYTE)((strcmp(defPlay, "AL") == 0) ? PLAY_ALL : PLAY_OFF);
    }

    void __cdecl AddSongs() {
        const Config::Settings& s = Config::gSettings;
        __try {
            int* maxSongs = (int*)MAX_SONGS;
            SongInfo** first = *(SongInfo***)(SONGS + SONGS_FIRST);
            SongInfo** last = *(SongInfo***)(SONGS + SONGS_LAST);
            if (gVanillaSongs >= 0 || first == NULL || last - first != *maxSongs)
                return;

            gVanillaSongs = *maxSongs;
            int added = 0;
            for (; added < s.SongCount && gVanillaSongs + added < PLAYLIST_SLOTS; ++added) {
                SongInfo* info = &gSongInfo[added];
                info->SongName = s.Songs[added].SongName;
                info->Artist = s.Songs[added].Artist;
                info->Album = s.Songs[added].Album;
                info->DefPlay = s.Songs[added].DefPlay;
                info->PathEvent = (int)s.Songs[added].PathEvent;
                ((SongsInsertMethod)SONGS_INSERT)((void*)SONGS, *(SongInfo***)(SONGS + SONGS_LAST), 1, &info);
            }
            *maxSongs = gVanillaSongs + added;
        }
        __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    }

    void __cdecl FixPlaylist() {
        __try {
            int total = *(const int*)MAX_SONGS;
            DWORD database = *(const DWORD*)FE_DATABASE;
            DWORD profile = (database != 0) ? *(const DWORD*)(database + DATABASE_PROFILE) : 0;
            if (profile == 0 || total <= 0 || total > PLAYLIST_SLOTS)
                return;

            JukeboxEntry* playlist = (JukeboxEntry*)(profile + PROFILE_PLAYLIST);
            SongInfo* const* songs = *(SongInfo* const* const*)(SONGS + SONGS_FIRST);
            int vanilla = (gVanillaSongs >= 0) ? gVanillaSongs : total;
            bool present[PLAYLIST_SLOTS] = { false };
            bool kept[PLAYLIST_SLOTS] = { false };
            for (int slot = 0; slot < total; ++slot)
                if (playlist[slot].SongIndex < (DWORD)total && !present[playlist[slot].SongIndex])
                    present[playlist[slot].SongIndex] = kept[slot] = true;

            for (int index = 0; index < total; ++index) {
                int slot = vanilla;
                if (present[index])
                    continue;
                while (slot < total && kept[slot])
                    ++slot;
                if (slot >= total)
                    for (slot = 0; slot < total && kept[slot]; ++slot) {}
                if (slot >= total)
                    break;

                playlist[slot].SongIndex = (DWORD)index;
                playlist[slot].Playability = (songs != NULL && songs[index] != NULL) ? Playable(songs[index]->DefPlay) : (BYTE)PLAY_OFF;
                kept[slot] = true;
            }
        }
        __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    }

    bool IsSongHeadTest(const BYTE* map, DWORD at) {
        int form = map[at + 6];
        int clause = (form >> 4) & 7;
        return SFXCTL_Pathfinder::MapDword(map, at) == (DWORD)ACTION_TRACKS && (map[at + 5] & 0x7F) == TEST_CONDITION && (form & 0x0F) == TEST_BUILTIN_IS_CONSTANT
            && (clause == TEST_IF || clause == TEST_ELSE_IF) && SFXCTL_Pathfinder::MapWord(map, at + 8) == BUILTIN_PART;
    }

    void ScanSongEndings(const BYTE* map) {
        bool themes = false;
        bool variable = false;
        gSongMap = map;
        gSongEndReady = false;
        gSongHeadCount = 0;
        if (SFXCTL_Pathfinder::MapDword(map, 0) != (DWORD)SFXCTL_Pathfinder::PATH_MAP_MAGIC)
            return;

        for (int v = 0; v < map[MAP_VARIABLE_COUNT]; ++v)
            if (strncmp((const char*)(map + SFXCTL_Pathfinder::MapDword(map, MAP_VARIABLE_TABLE) + VARIABLE_SIZE * v), kSongEndVariable, VARIABLE_NAME_SIZE) == 0)
                variable = true;

        for (int e = 0; e < map[MAP_EVENT_COUNT]; ++e) {
            DWORD record = (DWORD)SFXCTL_Pathfinder::MapWord(map, SFXCTL_Pathfinder::MapDword(map, MAP_EVENT_TABLE) + 2 * e) * 4;
            DWORD id = SFXCTL_Pathfinder::MapDword(map, record + MAP_EVENT_ID) & 0x00FFFFFF;
            if (id == PURSUIT_THEME_EVENT)
                themes = true;
            for (int a = 0; id == SONG_END_JUMP_EVENT && a < map[record + EVENT_ACTION_COUNT] && gSongHeadCount < MOST_SONG_HEADS; ++a) {
                DWORD at = record + EVENT_FIRST_ACTION + ACTION_SIZE * a;
                if (IsSongHeadTest(map, at))
                    gSongHeads[gSongHeadCount++] = SFXCTL_Pathfinder::MapWord(map, at + 10);
            }
        }

        gSongEndReady = variable && themes && gSongHeadCount > 0;
    }

    const BYTE* MapOfTrack(DWORD track) {
        for (int p = 0; p < PATH_PROJECT_COUNT; ++p) {
            DWORD project = ((const DWORD*)PATH_PROJECTS)[p];
            for (int t = 0; project != 0 && t < PATH_TRACK_COUNT; ++t)
                if (*(const DWORD*)(project + PATH_PROJECT_TRACKS + sizeof(DWORD) * t) == track)
                    return *(const BYTE* const*)(project + SFXCTL_Pathfinder::PATH_PROJECT_MAP);
        }
        return NULL;
    }

    bool SongPlaying(int track, const BYTE* self) {
        __try {
            int status = ((PathTrackFunction)PATH_TRACK_STATUS)(track);
            DWORD data = (DWORD)((PathTrackFunction)PATH_TRACK_OF)(track);
            const BYTE* map = (data != 0) ? MapOfTrack(data) : NULL;
            bool song = false;
            if (map == NULL)
                return false;
            if (map != gSongMap)
                ScanSongEndings(map);

            int part = SFXCTL_Pathfinder::PlayingPart(map, *(const short*)(data + TRACK_NODE));
            for (int i = 0; i < gSongHeadCount; ++i)
                if (gSongHeads[i] == part)
                    song = true;
            return song && gSongEndReady && *(const int*)(self + PREV_MUSIC_TYPE) == MUSIC_LICENSED
                && (status == TRACK_QUEUEING || status == TRACK_READY || status == TRACK_PLAYING || status == TRACK_FADING);
        }
        __except (EXCEPTION_EXECUTE_HANDLER) {
            return false;
        }
    }

    int __cdecl StopOrEndSong(int track, const BYTE* self) {
        SFXCTL_Pathfinder::RestartTrack();
        bool ending = Config::gSettings.SongEndingTransitions && SongPlaying(track, self);
        ((PathSetNamedValueFunction)PATH_SET_NAMED_VALUE)(track, kSongEndVariable, ending ? 1 : 0);
        return ending ? 0 : ((PathTrackFunction)PATH_STOP)(track);
    }

    __declspec(naked) void PlaylistDefaultsStub() {
        __asm {
            pushfd
            pushad
            call AddSongs
            popad
            popfd
            mov  eax, dword ptr ds:[MAX_SONGS]
            jmp  dword ptr [gPlaylistDefaultsBack]
        }
    }

    __declspec(naked) void InitializeEATraxStub() {
        __asm {
            pushfd
            pushad
            call FixPlaylist
            popad
            popfd
            mov  eax, dword ptr ds:[FE_DATABASE]
            jmp  dword ptr [gInitializeEATraxBack]
        }
    }

    __declspec(naked) void InteractiveStopStub() {
        __asm {
            push esi
            push dword ptr [esp + 8]
            call StopOrEndSong
            add  esp, 8
            ret
        }
    }

    bool SongHooks(bool write) {
        return Hook::Branch(PLAYLIST_DEFAULTS_SITE, kMaxSongsLoad, sizeof(kMaxSongsLoad), Hook::OPCODE_JUMP, (const void*)&PlaylistDefaultsStub, write)
            && Hook::Branch(INITIALIZE_EATRAX_SITE, kFEDatabaseLoad, sizeof(kFEDatabaseLoad), Hook::OPCODE_JUMP, (const void*)&InitializeEATraxStub, write);
    }

    void Init() {
        if (Config::gSettings.SongCount > 0 && SongHooks(false))
            SongHooks(true);
        Hook::Redirect(INTERACTIVE_STOP_SITE, PATH_STOP, (const void*)&InteractiveStopStub, true);
    }

}
