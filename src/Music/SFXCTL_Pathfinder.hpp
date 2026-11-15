#pragma once
#include <windows.h>

#define PATH_PROJECT_MAP                 0x018
#define PATH_PROJECT_TRACKS              0x040
#define PATH_MAP_MAGIC                   0x50464478
#define NO_NODE                          (-1)
#define MAP_WORD(map, at)                (*(const WORD*)((const BYTE*)(map) + (at)))
#define MAP_DWORD(map, at)               (*(const DWORD*)((const BYTE*)(map) + (at)))

namespace SFXCTL_Pathfinder {

    void Init();
    int  PlayingPart(const BYTE* map, int node);
    bool TrackActive();
    bool GamePaused();
    void RestartTrack();

}
