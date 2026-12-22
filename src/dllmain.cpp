#include "Config.h"
#include "Music/SFXCTL_Pathfinder.h"
#include "Music/MusicFlow.h"
#include "Music/SFXObj_PFEATrax.h"
#include "Speech/SoundAI.h"

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(module);
        Config::Load(module);
        SFXCTL_Pathfinder::Init();
        MusicFlow::Init();
        SFXObj_PFEATrax::Init();
        SoundAI::Init();
    }
    return TRUE;
}
