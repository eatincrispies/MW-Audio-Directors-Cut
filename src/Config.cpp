#include "Config.hpp"
#include "Memory.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace {

    #define MOST_LINE                        512
    #define MOST_KPH                         1000
    #define TOML_EXTENSION                   ".toml"
    #define SONG_SECTION                     "[[Song]]"
    #define DEFAULT_DEF_PLAY                 "IG"

    struct Key {
        const char* section;
        const char* name;
        bool*       on;
        float*      kph;
    };

    const BYTE kByteOrderMark[] = { 0xEF, 0xBB, 0xBF };

    const Key kKeys[] = {
        { "",                   "Unused Theme 1",          &Config::gSettings.UnusedTheme[0],        NULL },
        { "",                   "Unused Theme 2",          &Config::gSettings.UnusedTheme[1],        NULL },
        { "",                   "Unused Theme 3",          &Config::gSettings.UnusedTheme[2],        NULL },
        { "",                   "Unused Cooldown Theme",   &Config::gSettings.UnusedCooldownTheme,   NULL },
        { "",                   "Unused Busted Theme",     &Config::gSettings.UnusedBustedTheme,     NULL },
        { "",                   "Song Ending Transitions", &Config::gSettings.SongEndingTransitions, NULL },
        { "[InterruptRam]",     "MinPlayerSpeed",          NULL, &Config::gSettings.InterruptRamMinPlayerSpeed },
        { "[InterruptRamHigh]", "MinPlayerSpeed",          NULL, &Config::gSettings.InterruptRamHighMinPlayerSpeed },
        { "[CallForEV]",        "UnitsDown",               &Config::gSettings.CallForEVUnitsDown,    NULL },
        { "[CallForEV]",        "HeliDown",                &Config::gSettings.CallForEVHeliDown,     NULL }
    };

    char* Trim(char* text);
    char* StripComment(char* line);
    char* Unquote(char* text);

    void ApplyKey(const char* section, const char* key, const char* value) {
        for (int i = 0; i < COUNT_OF(kKeys); ++i) {
            if (strcmp(section, kKeys[i].section) != 0 || strcmp(key, kKeys[i].name) != 0) continue;
            char* end = NULL;
            double kph = strtod(value, &end);
            if (kKeys[i].kph != NULL && end != value && kph >= 0 && kph <= MOST_KPH) *kKeys[i].kph = (float)kph;
            if (kKeys[i].on != NULL && _stricmp(value, "true") == 0) *kKeys[i].on = true;
            if (kKeys[i].on != NULL && _stricmp(value, "false") == 0) *kKeys[i].on = false;
        }
    }

    void ApplySong(Config::Song* song, const char* key, char* value) {
        if (strcmp(key, "PathEvent") == 0) {
            char* end = NULL;
            unsigned long number = strtoul(value, &end, 0);
            if (end != value && *end == '\0') song->PathEvent = (DWORD)number;
        } else if (*value == '"' && Unquote(value) != NULL) {
            if (strcmp(key, "Album") == 0)         strncpy(song->Album, value, SONG_TEXT - 1);
            else if (strcmp(key, "Artist") == 0)   strncpy(song->Artist, value, SONG_TEXT - 1);
            else if (strcmp(key, "SongName") == 0) strncpy(song->SongName, value, SONG_TEXT - 1);
            else if (strcmp(key, "DefPlay") == 0)  strncpy(song->DefPlay, value, DEF_PLAY_TEXT - 1);
        }
    }

}

namespace Config {

    Settings gSettings = { { true, true, true }, true, true, true, 48.0f, 48.0f, true, true };

    void Load(HMODULE module) {
        char path[MAX_PATH] = "";
        char line[MOST_LINE];
        char section[MOST_LINE] = "";
        Song* song = NULL;
        DWORD length = GetModuleFileNameA(module, path, MAX_PATH);
        char* dot = (length > 0 && length < MAX_PATH) ? strrchr(path, '.') : NULL;
        if (dot == NULL || dot < strrchr(path, '\\') || (size_t)(dot - path) + sizeof(TOML_EXTENSION) > MAX_PATH) return;
        strcpy(dot, TOML_EXTENSION);
        FILE* file = fopen(path, "r");
        if (file == NULL) return;

        while (fgets(line, sizeof(line), file) != NULL) {
            char* key = Trim(StripComment(line + ((memcmp(line, kByteOrderMark, sizeof(kByteOrderMark)) == 0) ? sizeof(kByteOrderMark) : 0)));
            if (*key == '[') {
                strcpy(section, key);
                song = (strcmp(key, SONG_SECTION) == 0 && gSettings.SongCount < MOST_SONGS) ? &gSettings.Songs[gSettings.SongCount++] : NULL;
                if (song != NULL) strcpy(song->DefPlay, DEFAULT_DEF_PLAY);
                continue;
            }
            char* value = (*key == '"') ? Unquote(key) : key;
            value = (value != NULL) ? strchr(value, '=') : NULL;
            if (value == NULL) continue;
            *value = '\0';
            Trim(key);
            if (song != NULL) ApplySong(song, key, Trim(value + 1));
            else ApplyKey(section, key, Trim(value + 1));
        }
        fclose(file);

        int kept = 0;
        for (int i = 0; i < gSettings.SongCount; ++i)
            if (gSettings.Songs[i].PathEvent != 0 && gSettings.Songs[i].SongName[0] != '\0') gSettings.Songs[kept++] = gSettings.Songs[i];
        gSettings.SongCount = kept;
    }

}

namespace {

    char* Trim(char* text) {
        while (*text == ' ' || *text == '\t') ++text;
        size_t length = strlen(text);
        while (length > 0 && strchr(" \t\r\n", text[length - 1]) != NULL) text[--length] = '\0';
        return text;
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

    char* Unquote(char* text) {
        char* out = text;
        for (char* at = text + 1; *at != '\0'; ++at) {
            if (*at == '"') {
                *out = '\0';
                return at + 1;
            }
            if (*at == '\\' && at[1] != '\0') ++at;
            *out++ = *at;
        }
        return NULL;
    }

}
