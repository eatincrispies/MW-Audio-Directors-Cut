#pragma once
#include "SFXCTL_Pathfinder.h"

namespace MusicFlow {

    enum Address { FLOW_UPDATE_SLOT = 0x008B1F50, FLOW_CHANGE_TO_SLOT = 0x008B1F58, FLOW_UPDATE = 0x0071F4A0, FLOW_CHANGE_TO = 0x00704C00 };
    enum Layout  { FLOW_STATE = 0x004, PURSUIT_STATUS = 0x114, PURSUIT_BUSTED_TIMER = 0x0DC };
    enum Timing  { MS_PER_SECOND = 1000, BUST_STARTED_MS = 30, BUST_CLOSING_IN_MS = 1500, BUST_CLEAR_UPDATES = 20 };
    enum State   { STATE_CHASE = 0, STATE_CLOSING_IN = 1, STATE_PULLING_AWAY = 2, STATE_COOLDOWN = 3, PURSUIT_COOLDOWN = 2 };

    typedef void (__thiscall* UpdateMethod)(void* flow);
    typedef void (__thiscall* ChangeToMethod)(void* flow, int state);

    int gBustClear = 0;

    void* Pursuit()                       { return Hook::Read<void*>(Hook::Read<void*>((const void*)Hook::SOUND_AI, 0), Hook::SOUND_AI_PURSUIT); }
    bool  InCooldown()                    { return Hook::CallIntMethod(Pursuit(), PURSUIT_STATUS) == PURSUIT_COOLDOWN; }
    int   BustTimerMs()                   { return (int)(Hook::Read<float>(Pursuit(), PURSUIT_BUSTED_TIMER) * MS_PER_SECOND); }
    bool  IsTrackMusic(int state)         { return state == STATE_CHASE || state == STATE_PULLING_AWAY; }
    bool  IsPursuitMusic(int state)       { return IsTrackMusic(state) || state == STATE_CLOSING_IN; }
    void  ChangeTo(void* flow, int state) { ((ChangeToMethod)FLOW_CHANGE_TO)(flow, state); }

    void __fastcall ChangeToHook(void* flow, void*, int state) {
        int playing = Hook::Read<int>(flow, FLOW_STATE);
        if (state != playing && SFXCTL_Pathfinder::GamePaused())
            return;
        if (IsPursuitMusic(state) && InCooldown())
            state = STATE_COOLDOWN;

        bool switchesPart = IsTrackMusic(state) || (state == STATE_CLOSING_IN && BustTimerMs() < BUST_CLOSING_IN_MS);
        if (switchesPart && IsTrackMusic(playing) && SFXCTL_Pathfinder::TrackActive())
            return;

        ChangeTo(flow, state);
    }

    void __fastcall UpdateHook(void* flow, void*) {
        ((UpdateMethod)FLOW_UPDATE)(flow);
        int state = Hook::Read<int>(flow, FLOW_STATE);
        if (!IsPursuitMusic(state) || SFXCTL_Pathfinder::GamePaused())
            return;

        if (InCooldown()) {
            ChangeTo(flow, STATE_COOLDOWN);
        } else if (!SFXCTL_Pathfinder::TrackActive()) {
            gBustClear = 0;
        } else if (IsTrackMusic(state)) {
            gBustClear = 0;
            if (BustTimerMs() >= BUST_CLOSING_IN_MS)
                ChangeTo(flow, STATE_CLOSING_IN);
        } else {
            gBustClear = (BustTimerMs() > BUST_STARTED_MS) ? 0 : gBustClear + 1;
            if (gBustClear < BUST_CLEAR_UPDATES)
                return;
            gBustClear = 0;
            ChangeTo(flow, STATE_CHASE);
        }
    }

    bool FlowHooks(bool write) {
        return Hook::Pointer(FLOW_CHANGE_TO_SLOT, FLOW_CHANGE_TO, (const void*)&ChangeToHook, write)
            && Hook::Pointer(FLOW_UPDATE_SLOT, FLOW_UPDATE, (const void*)&UpdateHook, write);
    }

    void Init() {
        if (FlowHooks(false))
            FlowHooks(true);
    }

}
