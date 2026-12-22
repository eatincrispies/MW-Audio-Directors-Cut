#pragma once
#include "Hook.h"

namespace Config {

    enum Limits { RESTORED_THEMES = 3, MOST_SONGS = 30, SONG_TEXT = 128, MOST_LINE = 512, MOST_KPH = 1000 };

    struct Song {
        char  Album[SONG_TEXT];
        char  Artist[SONG_TEXT];
        char  SongName[SONG_TEXT];
        char  DefPlay[8];
        DWORD PathEvent;
    };

    struct Settings {
        bool  UnusedTheme[RESTORED_THEMES];
        bool  UnusedCooldownTheme;
        bool  UnusedBustedTheme;
        bool  SongEndingTransitions;
        float ScreamMinSpeed;
        float HighScreamMinSpeed;
        bool  CallEMSOnUnitsDown;
        bool  CallEMSOnHeliDown;
        Song  Songs[MOST_SONGS];
        int   SongCount;
    };

    struct Key {
        const char* section;
        const char* name;
        bool*       on;
        float*      kph;
    };

    Settings gSettings = { { true, true, true }, true, true, true, 48.0f, 48.0f, true, true };

    const Key kKeys[] = {
        { "[PursuitMusic]", "UnusedTheme1",          &gSettings.UnusedTheme[0],        NULL },
        { "[PursuitMusic]", "UnusedTheme2",          &gSettings.UnusedTheme[1],        NULL },
        { "[PursuitMusic]", "UnusedTheme3",          &gSettings.UnusedTheme[2],        NULL },
        { "[PursuitMusic]", "UnusedCooldownTheme",   &gSettings.UnusedCooldownTheme,   NULL },
        { "[PursuitMusic]", "UnusedBustedTheme",     &gSettings.UnusedBustedTheme,     NULL },
        { "[CopSpeech]",    "ScreamMinSpeed",        NULL, &gSettings.ScreamMinSpeed },
        { "[CopSpeech]",    "HighScreamMinSpeed",    NULL, &gSettings.HighScreamMinSpeed },
        { "[CopSpeech]",    "CallEMSOnUnitsDown",    &gSettings.CallEMSOnUnitsDown,    NULL },
        { "[CopSpeech]",    "CallEMSOnHeliDown",     &gSettings.CallEMSOnHeliDown,     NULL },
        { "[EATrax]",       "SongEndingTransitions", &gSettings.SongEndingTransitions, NULL }
    };

    char* Trim(char* text) {
        while (*text == ' ' || *text == '\t')
            ++text;
        for (size_t length = strlen(text); length > 0 && strchr(" \t\r\n", text[length - 1]) != NULL; --length)
            text[length - 1] = '\0';
        return text;
    }

    char* Unquote(char* text) {
        char* out = text;
        for (char* at = text + 1; *at != '\0'; ++at) {
            if (*at == '"') {
                *out = '\0';
                return at + 1;
            }
            if (*at == '\\' && at[1] != '\0')
                ++at;
            *out++ = *at;
        }
        return NULL;
    }

    char* StripComment(char* line) {
        bool quoted = false;
        for (char* at = line; *at != '\0'; ++at) {
            if (*at == '\\' && quoted && at[1] != '\0') {
                ++at;
            } else if (*at == '"') {
                quoted = !quoted;
            } else if (*at == '#' && !quoted) {
                *at = '\0';
                break;
            }
        }
        return line;
    }

    void ReadKey(const char* section, const char* key, const char* value) {
        char* end = NULL;
        double kph = strtod(value, &end);
        for (int i = 0; i < Hook::CountOf(kKeys); ++i) {
            if (strcmp(section, kKeys[i].section) != 0 || strcmp(key, kKeys[i].name) != 0)
                continue;
            if (kKeys[i].kph != NULL && end != value && kph >= 0 && kph <= MOST_KPH)
                *kKeys[i].kph = (float)kph;
            if (kKeys[i].on != NULL && (_stricmp(value, "true") == 0 || _stricmp(value, "false") == 0))
                *kKeys[i].on = (_stricmp(value, "true") == 0);
        }
    }

    void ReadSongKey(Song* song, const char* key, char* value) {
        char* end = NULL;
        unsigned long number = strtoul(value, &end, 0);
        if (strcmp(key, "PathEvent") == 0) {
            if (end != value && *end == '\0')
                song->PathEvent = (DWORD)number;
        } else if (*value == '"' && Unquote(value) != NULL) {
            if (strcmp(key, "Album") == 0)
                strncpy(song->Album, value, SONG_TEXT - 1);
            if (strcmp(key, "Artist") == 0)
                strncpy(song->Artist, value, SONG_TEXT - 1);
            if (strcmp(key, "SongName") == 0)
                strncpy(song->SongName, value, SONG_TEXT - 1);
            if (strcmp(key, "DefPlay") == 0)
                strncpy(song->DefPlay, value, sizeof(song->DefPlay) - 1);
        }
    }

    void Load(HMODULE module) {
        char path[MAX_PATH] = "";
        char line[MOST_LINE];
        char section[MOST_LINE] = "";
        Song* song = NULL;
        DWORD length = GetModuleFileNameA(module, path, MAX_PATH);
        char* dot = (length > 0 && length < MAX_PATH) ? strrchr(path, '.') : NULL;
        if (dot == NULL || dot < strrchr(path, '\\') || (size_t)(dot - path) + sizeof(".toml") > MAX_PATH)
            return;

        strcpy(dot, ".toml");
        FILE* file = fopen(path, "r");
        if (file == NULL)
            return;

        while (fgets(line, sizeof(line), file) != NULL) {
            char* key = Trim(StripComment(line + ((memcmp(line, "\xEF\xBB\xBF", 3) == 0) ? 3 : 0)));
            if (*key == '[') {
                strcpy(section, key);
                song = (strcmp(key, "[[Song]]") == 0 && gSettings.SongCount < MOST_SONGS) ? &gSettings.Songs[gSettings.SongCount++] : NULL;
                if (song != NULL)
                    strcpy(song->DefPlay, "IG");
                continue;
            }

            char* value = (*key == '"') ? Unquote(key) : key;
            value = (value != NULL) ? strchr(value, '=') : NULL;
            if (value == NULL)
                continue;

            *value = '\0';
            Trim(key);
            if (song != NULL)
                ReadSongKey(song, key, Trim(value + 1));
            else
                ReadKey(section, key, Trim(value + 1));
        }
        fclose(file);

        int kept = 0;
        for (int i = 0; i < gSettings.SongCount; ++i)
            if (gSettings.Songs[i].PathEvent != 0 && gSettings.Songs[i].SongName[0] != '\0')
                gSettings.Songs[kept++] = gSettings.Songs[i];
        gSettings.SongCount = kept;
    }

}
