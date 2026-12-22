#pragma once
#include "../Config.h"

namespace SoundAI {

    enum Site      { ON_COLLISION_GATES = 0x0071C2FA, ON_COLLISION_BRAKING_GATE = 0x0071C32B, ON_COLLISION_BRAKING_PASS = 0x0071C331,
                     ON_COLLISION_REACTION = 0x0071C383, ON_COLLISION_DONE = 0x0071C910, PREVALIDATE_POST_VALIDATE = 0x0070CD1A,
                     GETNEXTEVENT_POST_VALIDATE = 0x00711AAD, SERVICE_DECISION = 0x00714112, SERVICE_PLAY = 0x0071411A, SERVICE_REQUEUE = 0x00714272,
                     HELI_UPDATE_SITE = 0x007213DB, SPEECH_UPDATE_SITE = 0x004D089E, PERP_BUSTED_SITE = 0x00700FB6, NIS_CLEAR_SITE = 0x006F73B7,
                     NIS_REPLY_SITE = 0x006F73CB, CHOOSE_TAKES_SITE = 0x008339DD, PLAYBACK_COMPLETE_SITE = 0x0071E28F, DEDUCE_PRE_VALIDATE = 0x0071447E, SERVICE_SORT = 0x0071404C,
                     GAS_STATION_CALL_SITE = 0x00708029 };
    enum Address   { WORLD_TIMER = 0x00925AE8, CHOOSE_TAKES = 0x00833382, SPEECH_BANKS = 0x009C2C10, MANAGER_PRE_VALIDATE = 0x0070CC30, MANAGER_POST_VALIDATE = 0x0070C600,
                     MANAGER_UPDATE = 0x00709A70, MANAGER_CLEAR_PLAYBACK = 0x0070E570, MANAGER_COP_SPEECH = 0x00992230, DISPATCH_ARREST_REPLY = 0x00717110,
                     EAX_IS_PAUSED = 0x004AE8B0, SND_STRM_IS_PLAYING = 0x004B21B0, SND_STRM_GET_STATUS = 0x004B2450, SND_STRM_GET_REQUEST_STATUS = 0x004B2480,
                     SND_STRM_PURGE = 0x004B2580, FIND_CLOSEST_COP = 0x00708390, STRING_TO_KEY = 0x004549B0, EVENT_ID_FROM_KEY = 0x004BA9B0,
                     SPEECH_EVENT_TABLE = 0x009933F0, MANAGER_NOTIFY_COMPLETION = 0x00712BF0, DISPATCH_EV_REPLY = 0x007177F0,
                     MANAGER_RECALL_EVENT = 0x0070C520, MANAGER_IS_QUEUED = 0x00709D00, SORT_EVENTS = 0x0070FBC0 };
    enum Layout    { SOUND_AI_DISPATCH = 0x0D8, SOUND_AI_HELI = 0x0E0, SOUND_AI_PLAYER_SPEED = 0x108, SOUND_AI_PURSUIT_STATE = 0x1D4,
                     SOUND_AI_PERP_FLAGS = 0x054, PERP_BUSTED_FLAG = 0x080, COLLISION_IMPULSE_A = 0x05C, COLLISION_IMPULSE_B = 0x06C,
                     COLLISION_INFO_ON_STACK = 0x0BC, SPEECH_EVENT_ID = 0x008, SPEECH_EVENT_PRIORITY = 0x03B, CALL_FOR_EV_TYPE = 0x044, SPEECH_FLAGS = 0x028, SPEECH_CHANNEL = 0x02C,
                     SPEECH_CURRENT_EVENT = 0x088, SPEECH_BUSY = 0x008, CHANNEL_STREAM = 0x004, COP_DESTROYED = 0x034, PROFILE_SPEEDO_UNITS = 0x03B,
                     SOUND_AI_ACTORS_FIRST = 0x05C, SOUND_AI_ACTORS_LAST = 0x060, ACTOR_SIZE = 0x008, ACTOR_COP = 0x004,
                     CHARACTER_VOICE = 0x00C, CHARACTER_BATTALION = 0x014, CHARACTER_DISTANCE = 0x02C, CHARACTER_ACTIVE = 0x035 };
    enum Slot      { COP_INTERRUPT_RAM = 0x010, COP_INTERRUPT_RAM_HIGH = 0x014, COP_GET_HANDLE = 0x028, COP_UPDATE = 0x054, COP_ARREST = 0x0E0,
                     COP_CALL_FOR_EV = 0x0FC, COP_UNIT_DISABLED = 0x100, COP_REAR_ENDED = 0x178, COP_HEAD_ON = 0x17C, COP_SIDE_SWIPED = 0x180,
                     COP_T_BONED = 0x184, PURSUIT_COPS_DESTROYED = 0x098 };
    enum Bank      { BANK_ENTRY_SIZE = 0x008, BANK_ENTRY_HEADER = 0x004, BANK_SAMPLE_ID = 0x000, BANK_VOICE = 0x002, BANK_DIMS = 0x004,
                     BANK_TAKE_COUNT = 0x005, BANK_TAKES = 0x00C, TAKE_TAGS = 0x002, DIMS_MASK = 0x07F,
                     CHOICE_BANK = 0x004, CHOICE_FIRST_CANDIDATE = 0x008, CANDIDATE_COUNT = 0x091, CANDIDATES = 0x092,
                     SAMPLE_INTERRUPT_RAM = 0x157, SAMPLE_INTERRUPT_RAM_HIGH = 0x170, SAMPLE_OWN_CALL_SIGN = 0x107,
                     SAMPLE_UNIT_CALL_SIGN = 0x116, SAMPLE_DISPATCH_CALL_SIGN = 0x13E, SAMPLE_SPEED = 0x0E3, SAMPLE_UPDATE_REQUEST = 0x122,
                     SAMPLE_CALL_FOR_EV = 0x0A0, MOST_VOICES = 10 };
    enum CallSign  { CALL_SIGN_LETTER = 0, CALL_SIGN_UNIT = 1, SPORT_LETTER = 4, MOST_UNITS = 8, NAME_UNSET = 0, NAME_X_RAY = 1, NAME_ZULU = 2,
                     MISFILED_VOICE = 5, MISFILED_X_RAY_TAKE = 34, RHINO_TWO_ONE_TAKE = 37, SPORT_BATTALION = 1 << SPORT_LETTER, PC_UPDATE_REQUEST_TAKES = 19 };
    enum Speed     { SPEED_UNIT = 0, SPEED_BAND = 1, UNIT_MPH = 1, OVER_THE_LIMIT = 0, SPEEDO_KPH = 1, PC_SPEED_TAKES = 30, NO_TAKE = -1,
                     DEMO_LOWEST_MPH = 60, PC_LOWEST_MPH = 100, DEMO_BAND_ZERO_MPH = 40, MPH_PER_BAND = 20 };
    enum Event     { EVENT_CALL_FOR_EV = 112, EVENT_INTERRUPT_RAM = 186, EVENT_INTERRUPT_RAM_HIGH = 198, EVENT_RAMMED_FIRST = 206, EVENT_RAMMED_LAST = 209, EVENT_EV_REPLY = 224, NO_EVENT = -1 };
    enum Value     { INTENSITY_NORMAL = 1, INTENSITY_HIGH = 2, EV_MULTIPLE_UNITS_DOWN = 1, EV_GAS_STATION = 2, EV_HELI_DOWN = 4, ABOUT_OTHER_UNIT = 1,
                     VALIDATE_KEEP = 0, VALIDATE_CUT_IN = 1, VALIDATE_DEFER = 4, CUT_IN_PRIORITY = 200, REPLY_PRIORITY = 100, EVERY_QUEUE = 4, REQUEST_PLAYING = 2 };
    enum Check     { CHECK_EXPIRY = 0x001, CHECK_MAX_PLAYBACK = 0x002, CHECK_INTERVAL = 0x008, CHECK_CULLING_RANGE = 0x010,
                     CHECK_DEP_FOLLOW = 0x020, CHECK_PLAYER_SPEED = 0x200 };
    enum Tuning    { RAMMED_KPH = 20, RAMMED_HIGH_KPH = 35, INTERRUPT_RAM_KPH = 35, INTERRUPT_RAM_HEADLONG_KPH = 45, INTERRUPT_RAM_HIGH_KPH = 55,
                     MEDIUM_SCREAM_PERCENT = 50, DEMO_SCREAM_PERCENT = 90, ZULU_PERCENT = 50,
                     PILEUP_WRECKS = 2, BRAWL_WRECKS = 3, ARREST_WAIT_MS = 8000, ARREST_HOLD_MS = 6000, SPEECH_RUNNING_MS = 500 };
    enum Ticks     { TICKS_PER_SECOND = 4000, SCREAM_GAP_TICKS = 9 * TICKS_PER_SECOND / 2, RAMMED_GAP_TICKS = 4 * TICKS_PER_SECOND,
                     CUT_IN_TICKS = 3 * TICKS_PER_SECOND, CALL_FOR_EV_TICKS = 15 * TICKS_PER_SECOND, STUCK_PLAYING_TICKS = TICKS_PER_SECOND / 4,
                     STUCK_WAITING_TICKS = TICKS_PER_SECOND, PILEUP_TICKS = 5 * TICKS_PER_SECOND, BRAWL_TICKS = 35 * TICKS_PER_SECOND, WRECK_SETTLE_TICKS = 3 * TICKS_PER_SECOND / 2,
                     HELI_WRECK_MATCH_TICKS = 3 * TICKS_PER_SECOND, HELI_CALL_TICKS = 3 * TICKS_PER_SECOND, CALL_WAIT_TICKS = 10 * TICKS_PER_SECOND, UNIT_DOWN_GAP_TICKS = 10 * TICKS_PER_SECOND,
                     EMS_GAP_TICKS = 30 * TICKS_PER_SECOND, EMS_REPEAT_TICKS = 120 * TICKS_PER_SECOND };

    struct StreamStatus {
        int requests;
        int head;
        int buffered;
    };

    struct RequestStatus {
        int state;
        int played;
        int buffered;
        int length;
    };

    typedef void* (__thiscall* PointerMethod)(void* object);
    typedef bool  (__thiscall* BoolMethod)(void* object);
    typedef void* (__thiscall* FindCopMethod)(void* soundAI, bool enforceLOS, bool includeHeli);
    typedef int   (__thiscall* EventIDMethod)(void* table, unsigned int key);
    typedef int   (__thiscall* StreamStatusMethod)(void* stream, StreamStatus* status);
    typedef int   (__thiscall* RequestStatusMethod)(void* stream, int request, RequestStatus* status);
    typedef int   (__cdecl* PreValidateFunction)(void* event);
    typedef int   (__cdecl* PostValidateFunction)(void* event, unsigned int mask);
    typedef int   (__cdecl* ChooseTakesFunction)(BYTE* list, void* event, BYTE* choice, void* item, void* params);
    typedef void  (__cdecl* SortFunction)(void** first, void** last, int count);
    typedef void  (__cdecl* CompletionFunction)(void* event, bool playbackComplete);
    typedef bool  (__cdecl* RecallFunction)(int eventID);
    typedef bool  (__cdecl* QueuedFunction)(int eventID, int queue);
    typedef void  (__cdecl* UpdateFunction)(float timestep);
    typedef void  (__cdecl* VoidFunction)(void);
    typedef bool  (__cdecl* BoolFunction)(void);
    typedef DWORD (__cdecl* KeyFunction)(const char* name);

    const float kKphPerMetrePerSecond        = 3.6f;
    const float kKphPerMph                   = 1.609344f;
    const char  kArrestEventName[]           = "Arrest_Arrest";
    const DWORD kUnsortedHitExits[]          = { 0x0071C27C, 0x0071C29F, 0x0071C2BB, 0x0071C2F4, 0x0071C439, 0x0071C44C };
    const DWORD kRammedSlots[]               = { 0, COP_REAR_ENDED, 0, COP_T_BONED, 0, COP_HEAD_ON, 0, COP_SIDE_SWIPED };
    const BYTE  kPCScreamTakes[2][MOST_VOICES] = { { 0, 0, 9, 10, 9, 10, 10, 10, 10, 10 }, { 0, 0, 10, 10, 10, 10, 10, 10, 10, 10 } };
    const WORD  kCallSignSamples[]           = { SAMPLE_OWN_CALL_SIGN, SAMPLE_UNIT_CALL_SIGN, SAMPLE_DISPATCH_CALL_SIGN };
    const BYTE  kPCCallSignTakes[3][MOST_VOICES] = { { 0, 0, 74, 64, 64, 65, 64, 64, 64, 0 }, { 0, 114, 64, 64, 64, 64, 64, 64, 64, 0 }, { 0, 84, 0, 0, 0, 0, 0, 0, 0, 0 } };
    const WORD  kEMSRequestTakes[MOST_VOICES] = { 0x0000, 0x0000, 0x0000, 0x1866, 0xC030, 0xF300, 0x00C6, 0x7986, 0xF3F8, 0x0000 };
    const BYTE  kBrakingGateCode[]           = { 0x0F, 0x85, 0xDF, 0x05, 0x00, 0x00 };
    const BYTE  kReactionCode[]              = { 0xD9, 0x44, 0x24, 0x1C, 0xD8, 0x1D, 0xEC, 0x10, 0x89, 0x00 };
    const BYTE  kDoneCode[]                  = { 0x5F, 0x5D, 0x8B, 0x8C, 0x24, 0xA4, 0x00, 0x00, 0x00 };
    const BYTE  kDecisionCode[]              = { 0x84, 0xDB, 0x0F, 0x84, 0x58, 0x01, 0x00, 0x00 };
    const BYTE  kPlayCode[]                  = { 0x8B, 0x5C, 0x24, 0x18 };
    const BYTE  kRequeueCode[]               = { 0x68, 0xD0, 0x33, 0x99, 0x00 };
    const BYTE  kHeliUpdateCode[]            = { 0x8B, 0x8D, 0xE0, 0x00, 0x00, 0x00, 0x8B, 0x01, 0xFF, 0x50, 0x54 };
    const BYTE  kGasStationCallCode[]        = { 0xFF, 0x92, 0xFC, 0x00, 0x00, 0x00 };
    const BYTE  kPerpBustedCode[]            = { 0x81, 0x4E, 0x54, 0x80, 0x00, 0x00, 0x00 };

    DWORD gCollisionDone                     = ON_COLLISION_DONE;
    DWORD gCollisionGates                    = ON_COLLISION_GATES;
    DWORD gServicePlay                       = SERVICE_PLAY;
    DWORD gServiceRequeue                    = SERVICE_REQUEUE;
    int   gArrestID                          = NO_EVENT;
    bool  gCutInPatched;
    bool  gCallingForEV;
    bool  gCallingForHeli;
    bool  gEMSRequested;
    bool  gStalling;
    bool  gArrestCalled;
    bool  gArrestStarted;
    bool  gHolding;
    bool  gReplyHeld;
    bool  gPileup;
    int   gCutInID;
    int   gCutInUntil;
    int   gRammedUntil;
    int   gScreamUntil;
    int   gScreamRollUntil;
    int   gCallForEVUntil;
    int   gEMSUntil;
    int   gPileupUntil;
    int   gHeliCallUntil;
    int   gUnitsCallUntil;
    int   gUnitDownUntil;
    int   gGasStationUntil;
    int   gCopsDestroyed;
    int   gWreckCount;
    int   gNewWrecks;
    int   gNewWrecksAt;
    int   gHeliWrecksPending;
    int   gHeliWreckAt;
    int   gStallSince;
    int   gStallPlayed;
    int   gStallRequest;
    int   gWreckTimes[BRAWL_WRECKS];
    void* gDownedHeli;
    void* gWatchedPursuit;
    void* gNamedPursuit;
    BYTE  gUnitNames[MOST_UNITS];
    DWORD gArrestCalledAt;
    DWORD gHoldSince;
    DWORD gSpeechRanAt;

    int   Now()                       { return *(volatile int*)WORLD_TIMER; }
    int   TicksSince(int start)       { return (int)((unsigned int)Now() - (unsigned int)start); }
    bool  Before(int until)           { return TicksSince(until) < 0; }
    void* GameSoundAI()               { return *(void* volatile*)Hook::SOUND_AI; }
    void* CopSpeech()                 { return *(void* volatile*)MANAGER_COP_SPEECH; }
    void  ClearPlayback()             { ((VoidFunction)MANAGER_CLEAR_PLAYBACK)(); }
    void  ArrestReply(void* dispatch) { ((Hook::VoidMethod)DISPATCH_ARREST_REPLY)(dispatch); }
    bool  ArrestPending()             { return gArrestCalled && gArrestID != NO_EVENT && GetTickCount() - gArrestCalledAt < ARREST_WAIT_MS; }
    bool  InSight(void* soundAI)      { return Hook::Read<int>(soundAI, SOUND_AI_PURSUIT_STATE) == 0; }
    bool  CallForEVQueued()           { return ((QueuedFunction)MANAGER_IS_QUEUED)(EVENT_CALL_FOR_EV, EVERY_QUEUE); }
    bool  OurCallForEV()              { return gCallingForEV && Before(gCallForEVUntil); }
    bool  OurHeliCall()               { return gCallingForHeli && OurCallForEV(); }

    void* FindGroundCop(void* soundAI) {
        void* cop = ((FindCopMethod)FIND_CLOSEST_COP)(soundAI, true, false);
        return (cop != NULL) ? cop : ((FindCopMethod)FIND_CLOSEST_COP)(soundAI, false, false);
    }

    bool OnDuty(const void* cop) {
        return Hook::Read<bool>(cop, CHARACTER_ACTIVE) && !Hook::Read<bool>(cop, COP_DESTROYED);
    }

    bool CanCallEMS(const void* cop) {
        unsigned int voice = Hook::Read<unsigned int>(cop, CHARACTER_VOICE);
        return voice < MOST_VOICES && kEMSRequestTakes[voice] != 0;
    }

    void* FindEMSCaller(void* soundAI) {
        void* caller = FindGroundCop(soundAI);
        if (caller == NULL || CanCallEMS(caller))
            return caller;

        caller = NULL;
        const BYTE* last = Hook::Read<const BYTE*>(soundAI, SOUND_AI_ACTORS_LAST);
        for (const BYTE* actor = Hook::Read<const BYTE*>(soundAI, SOUND_AI_ACTORS_FIRST); actor < last; actor += ACTOR_SIZE) {
            void* cop = Hook::Read<void*>(actor, ACTOR_COP);
            if (!OnDuty(cop) || !CanCallEMS(cop))
                continue;
            if (caller == NULL || Hook::Read<float>(cop, CHARACTER_DISTANCE) < Hook::Read<float>(caller, CHARACTER_DISTANCE))
                caller = cop;
        }
        return caller;
    }

    int CurrentEventID() {
        void* event = Hook::Read<void*>(CopSpeech(), SPEECH_CURRENT_EVENT);
        return (event != NULL) ? Hook::Read<int>(event, SPEECH_EVENT_ID) : NO_EVENT;
    }

    bool CallOnAir(int type) {
        void* event = Hook::Read<void*>(CopSpeech(), SPEECH_CURRENT_EVENT);
        return Hook::Read<int>(event, SPEECH_EVENT_ID) == EVENT_CALL_FOR_EV && Hook::Read<int>(event, CALL_FOR_EV_TYPE) == type;
    }

    bool ArrestSpeaking() {
        if (!ArrestPending())
            return false;

        bool current = (CurrentEventID() == gArrestID);
        if (current)
            gArrestStarted = true;
        return current || !gArrestStarted;
    }

    bool IsScream(int id) {
        return id == EVENT_INTERRUPT_RAM || id == EVENT_INTERRUPT_RAM_HIGH;
    }

    bool IsRammedLine(int id) {
        return id >= EVENT_RAMMED_FIRST && id <= EVENT_RAMMED_LAST;
    }

    bool EMSOnAir() {
        int id = CurrentEventID();
        return id == EVENT_CALL_FOR_EV || id == EVENT_EV_REPLY;
    }

    bool WinScreamRoll() {
        if (Before(gScreamRollUntil) || Before(gRammedUntil))
            return false;

        gScreamRollUntil = Now() + RAMMED_GAP_TICKS;
        return rand() % 100 < MEDIUM_SCREAM_PERCENT;
    }

    void CutIn(int eventID) {
        gCutInID = eventID;
        gCutInUntil = Now() + CUT_IN_TICKS;
    }

    bool __cdecl EventCutsIn(const void* event) {
        int id = Hook::Read<int>(event, SPEECH_EVENT_ID);
        return (gCutInID != 0 && Before(gCutInUntil) && id == gCutInID) || (id == EVENT_CALL_FOR_EV && OurHeliCall());
    }

    bool CallForEV(void* cop, int type) {
        if (cop == NULL || (type != EV_HELI_DOWN && Before(gEMSUntil)))
            return false;

        ((RecallFunction)MANAGER_RECALL_EVENT)(EVENT_CALL_FOR_EV);
        Hook::CallMethodWith(cop, COP_CALL_FOR_EV, type);
        if (!CallForEVQueued())
            return false;

        gCallingForEV = true;
        gCallingForHeli = (type == EV_HELI_DOWN);
        gCallForEVUntil = Now() + CALL_FOR_EV_TICKS;
        gEMSUntil = Now() + EMS_GAP_TICKS;
        return true;
    }

    void __fastcall GasStationCall(void* cop, void*, int type) {
        if (!Before(gGasStationUntil) && !Before(gEMSUntil))
            Hook::CallMethodWith(cop, COP_CALL_FOR_EV, type);
    }

    void __cdecl CollisionReaction(void* cop, const void* info, int impact) {
        const Config::Settings& s = Config::gSettings;
        float kph = (Hook::Read<float>(info, COLLISION_IMPULSE_A) + Hook::Read<float>(info, COLLISION_IMPULSE_B)) * kKphPerMetrePerSecond;
        float mph = Hook::Read<float>(GameSoundAI(), SOUND_AI_PLAYER_SPEED);
        float playerKph = ((mph < 0) ? -mph : mph) * kKphPerMph;
        DWORD rammed = (impact >= 0 && impact < Hook::CountOf(kRammedSlots)) ? kRammedSlots[impact] : 0;
        bool high = kph >= INTERRUPT_RAM_HIGH_KPH && playerKph >= s.HighScreamMinSpeed;
        bool medium = kph >= INTERRUPT_RAM_KPH && playerKph >= s.ScreamMinSpeed;
        bool headlong = medium && kph >= INTERRUPT_RAM_HEADLONG_KPH && (rammed == COP_T_BONED || rammed == COP_HEAD_ON);
        bool mayScream = !Before(gScreamUntil) && !EMSOnAir();
        int intensity = (kph >= RAMMED_HIGH_KPH) ? INTENSITY_HIGH : ((kph >= RAMMED_KPH) ? INTENSITY_NORMAL : 0);
        if (mayScream && (high || headlong || (medium && WinScreamRoll()))) {
            gScreamUntil = Now() + SCREAM_GAP_TICKS;
            gRammedUntil = Now() + RAMMED_GAP_TICKS;
            if (gCutInPatched)
                CutIn(high ? EVENT_INTERRUPT_RAM_HIGH : EVENT_INTERRUPT_RAM);
            Hook::CallMethod(cop, high ? COP_INTERRUPT_RAM_HIGH : COP_INTERRUPT_RAM);
        } else if (rammed != 0 && intensity != 0 && !Before(gRammedUntil)) {
            gRammedUntil = Now() + RAMMED_GAP_TICKS;
            Hook::CallMethodWith(cop, rammed, intensity);
        }
    }

    void __cdecl HeliUpdate(void* soundAI) {
        void* heli = Hook::Read<void*>(soundAI, SOUND_AI_HELI);
        bool wasDown = Hook::Read<bool>(heli, COP_DESTROYED);
        Hook::CallMethod(heli, COP_UPDATE);
        DWORD method = Hook::Method(heli, COP_GET_HANDLE);
        void* handle = (method != 0) ? ((PointerMethod)method)(heli) : NULL;
        if (!Hook::Read<bool>(heli, COP_DESTROYED) && handle == gDownedHeli)
            gDownedHeli = NULL;
        if (!Hook::Read<bool>(heli, COP_DESTROYED) || wasDown || handle == gDownedHeli)
            return;

        gDownedHeli = handle;
        ++gHeliWrecksPending;
        gHeliWreckAt = Now();
        if (Config::gSettings.CallEMSOnHeliDown)
            gHeliCallUntil = Now() + HELI_CALL_TICKS;
    }

    void WatchHeliDown() {
        void* soundAI = GameSoundAI();
        if (soundAI == NULL || !Before(gHeliCallUntil))
            return;

        bool inSight = InSight(soundAI);
        bool waiting = OurHeliCall() && CallForEVQueued();
        if ((waiting || !inSight) && TicksSince(gHeliWreckAt) < CALL_WAIT_TICKS)
            gHeliCallUntil = Now() + HELI_CALL_TICKS;
        if (CallOnAir(EV_HELI_DOWN))
            gHeliCallUntil = Now();
        else if (inSight && !waiting)
            CallForEV(FindEMSCaller(soundAI), EV_HELI_DOWN);
    }

    void __cdecl PerpBusted(void* soundAI) {
        *(DWORD*)((BYTE*)soundAI + SOUND_AI_PERP_FLAGS) |= PERP_BUSTED_FLAG;
        void* cop = FindGroundCop(soundAI);
        if (cop == NULL)
            return;
        if (gArrestID == NO_EVENT)
            gArrestID = ((EventIDMethod)EVENT_ID_FROM_KEY)((void*)SPEECH_EVENT_TABLE, ((KeyFunction)STRING_TO_KEY)(kArrestEventName));
        if (gArrestID == NO_EVENT)
            return;

        gArrestCalled = true;
        gArrestStarted = false;
        gArrestCalledAt = GetTickCount();
        if (gCutInPatched)
            CutIn(gArrestID);
        Hook::CallMethod(cop, COP_ARREST);
    }

    int WrecksWithin(int ticks) {
        int wrecks = 0;
        for (int i = 0; i < gWreckCount; ++i)
            if (TicksSince(gWreckTimes[i]) <= ticks)
                ++wrecks;
        return wrecks;
    }

    void CountWrecks(void* pursuit) {
        int destroyed = Hook::CallIntMethod(pursuit, PURSUIT_COPS_DESTROYED);
        if (gHeliWrecksPending > 0 && TicksSince(gHeliWreckAt) > HELI_WRECK_MATCH_TICKS)
            gHeliWrecksPending = 0;
        if (pursuit != gWatchedPursuit || destroyed < gCopsDestroyed) {
            gWatchedPursuit = pursuit;
            gCopsDestroyed = destroyed;
            gWreckCount = gNewWrecks = gHeliWrecksPending = 0;
            gUnitsCallUntil = Now();
            return;
        }

        if (destroyed > gCopsDestroyed && gNewWrecks == 0)
            gNewWrecksAt = Now();
        gNewWrecks += destroyed - gCopsDestroyed;
        gCopsDestroyed = destroyed;
        if (gNewWrecks == 0 || TicksSince(gNewWrecksAt) < WRECK_SETTLE_TICKS)
            return;

        int helis = (gHeliWrecksPending < gNewWrecks) ? gHeliWrecksPending : gNewWrecks;
        int wrecks = gNewWrecks - helis;
        gHeliWrecksPending -= helis;
        gNewWrecks = 0;
        for (int i = 0; i < wrecks; ++i) {
            if (gWreckCount == BRAWL_WRECKS)
                memmove(gWreckTimes, gWreckTimes + 1, sizeof(int) * (--gWreckCount));
            gWreckTimes[gWreckCount++] = Now();
        }
        if (wrecks > 0) {
            gPileup = WrecksWithin(PILEUP_TICKS) >= PILEUP_WRECKS || WrecksWithin(BRAWL_TICKS) >= BRAWL_WRECKS;
            gUnitsCallUntil = Now() + CALL_WAIT_TICKS;
        }
    }

    void WatchUnitsDown() {
        void* soundAI = GameSoundAI();
        CountWrecks(Hook::Read<void*>(soundAI, Hook::SOUND_AI_PURSUIT));
        if (!Before(gUnitsCallUntil) || !InSight(soundAI))
            return;

        void* cop = FindEMSCaller(soundAI);
        if (cop == NULL)
            return;

        gUnitsCallUntil = Now();
        if (gPileup && Config::gSettings.CallEMSOnUnitsDown && !Before(gPileupUntil) && CallForEV(cop, EV_MULTIPLE_UNITS_DOWN)) {
            gWreckCount = 0;
            gPileupUntil = Now() + EMS_REPEAT_TICKS;
            gUnitDownUntil = Now() + UNIT_DOWN_GAP_TICKS;
        } else if (!Before(gUnitDownUntil)) {
            gUnitDownUntil = Now() + UNIT_DOWN_GAP_TICKS;
            Hook::CallMethodWith(cop, COP_UNIT_DISABLED, ABOUT_OTHER_UNIT);
        }
    }

    void WatchArrest() {
        gSpeechRanAt = GetTickCount();
        bool speaking = ArrestSpeaking();
        if (!gHolding && gArrestCalled && !ArrestPending())
            gArrestCalled = false;
        if (!gHolding || (speaking && GetTickCount() - gHoldSince < ARREST_HOLD_MS))
            return;

        gHolding = false;
        gArrestCalled = false;
        ClearPlayback();
        void* dispatch = gReplyHeld ? Hook::Read<void*>(GameSoundAI(), SOUND_AI_DISPATCH) : NULL;
        gReplyHeld = false;
        if (dispatch != NULL)
            ArrestReply(dispatch);
    }

    void WatchRadio() {
        void* speech = CopSpeech();
        BYTE* channel = Hook::Read<BYTE*>(speech, SPEECH_CHANNEL);
        void* stream = (channel != NULL) ? channel + CHANNEL_STREAM : NULL;
        bool busy = (Hook::Read<unsigned int>(speech, SPEECH_FLAGS) & SPEECH_BUSY) != 0;
        StreamStatus status = { 0, 0, 0 };
        RequestStatus request = { 0, 0, 0, 0 };

        if (stream == NULL || !busy || ((BoolFunction)EAX_IS_PAUSED)() || !((BoolMethod)SND_STRM_IS_PLAYING)(stream)
            || ((StreamStatusMethod)SND_STRM_GET_STATUS)(stream, &status) < 0 || status.requests <= 0
            || ((RequestStatusMethod)SND_STRM_GET_REQUEST_STATUS)(stream, status.head, &request) < 0) {
            gStalling = false;
        } else if (!gStalling || request.played != gStallPlayed || status.head != gStallRequest) {
            gStalling = true;
            gStallPlayed = request.played;
            gStallRequest = status.head;
            gStallSince = Now();
        } else if (TicksSince(gStallSince) >= ((request.state == REQUEST_PLAYING) ? STUCK_PLAYING_TICKS : STUCK_WAITING_TICKS)) {
            ((Hook::IntMethod)SND_STRM_PURGE)(stream);
            gStalling = false;
        }
    }

    void __cdecl SortCutInsHook(void** first, void** last, int count) {
        ((SortFunction)SORT_EVENTS)(first, last, count);
        for (void** event = first; event < last; ++event) {
            if (EventCutsIn(*event)) {
                void* ours = *event;
                *event = *first;
                *first = ours;
                return;
            }
        }
    }

    int __cdecl PreValidateHook(void* event) {
        int result = ((PreValidateFunction)MANAGER_PRE_VALIDATE)(event);
        int id = Hook::Read<int>(event, SPEECH_EVENT_ID);
        if (id == EVENT_EV_REPLY)
            *((BYTE*)event + SPEECH_EVENT_PRIORITY) = REPLY_PRIORITY;
        if (result != VALIDATE_KEEP || !EventCutsIn(event))
            return result;

        *((BYTE*)event + SPEECH_EVENT_PRIORITY) = CUT_IN_PRIORITY;
        return VALIDATE_CUT_IN;
    }

    int __cdecl PostValidateHook(void* event, unsigned int mask) {
        int id = Hook::Read<int>(event, SPEECH_EVENT_ID);
        if (id == gArrestID && ArrestPending()) {
            mask &= CHECK_MAX_PLAYBACK;
        } else if (IsScream(id)) {
            mask &= ~(CHECK_PLAYER_SPEED | CHECK_INTERVAL | CHECK_CULLING_RANGE);
            if (EventCutsIn(event))
                mask &= CHECK_EXPIRY | CHECK_MAX_PLAYBACK;
        } else if (IsRammedLine(id)) {
            mask &= ~(CHECK_PLAYER_SPEED | CHECK_INTERVAL);
        } else if (id == EVENT_CALL_FOR_EV && OurCallForEV()) {
            mask &= ~(CHECK_EXPIRY | CHECK_DEP_FOLLOW | (gCallingForHeli ? CHECK_INTERVAL : 0));
        } else if (id == EVENT_EV_REPLY) {
            mask &= ~CHECK_INTERVAL;
        }

        int result = ((PostValidateFunction)MANAGER_POST_VALIDATE)(event, mask);
        bool wouldCutOff = (IsScream(id) || IsRammedLine(id)) && (EMSOnAir() || IsScream(CurrentEventID()));
        return (result == VALIDATE_KEEP && wouldCutOff) ? VALIDATE_DEFER : result;
    }

    void WatchGasStationCall() {
        if (!CallOnAir(EV_GAS_STATION))
            return;

        gGasStationUntil = Now() + EMS_REPEAT_TICKS;
        gEMSUntil = Now() + EMS_GAP_TICKS;
    }

    void WatchCallSigns() {
        void* soundAI = GameSoundAI();
        void* pursuit = (soundAI != NULL) ? Hook::Read<void*>(soundAI, Hook::SOUND_AI_PURSUIT) : NULL;
        if (pursuit == gNamedPursuit)
            return;

        gNamedPursuit = pursuit;
        memset(gUnitNames, NAME_UNSET, sizeof(gUnitNames));
    }

    int TakeTag(const BYTE* bank, int take, int tag) {
        return bank[BANK_TAKES + take * (TAKE_TAGS + (bank[BANK_DIMS] & DIMS_MASK)) + TAKE_TAGS + tag];
    }

    int PCCallSignTakes(WORD sample, WORD voice) {
        for (int i = 0; i < Hook::CountOf(kCallSignSamples); ++i)
            if (kCallSignSamples[i] == sample)
                return kPCCallSignTakes[i][voice];
        return 0;
    }

    int DemoTakes(const BYTE* takes, int count, int pcTakes) {
        int demo = 0;
        for (int i = 0; i < count; ++i)
            if (takes[i] >= pcTakes)
                ++demo;
        return demo;
    }

    int KeepTakes(BYTE* list, BYTE* takes, int count, int pcTakes, bool demo) {
        int kept = 0;
        for (int i = 0; i < count; ++i)
            if ((takes[i] >= pcTakes) == demo)
                takes[kept++] = takes[i];
        list[CANDIDATE_COUNT] = (BYTE)(list[CANDIDATE_COUNT] - (count - kept));
        return kept;
    }

    int ChooseScream(const BYTE* bank, BYTE* list, BYTE* takes, int count, int pcTakes) {
        int demo = DemoTakes(takes, count, pcTakes);
        if (bank[BANK_TAKE_COUNT] <= pcTakes || demo == 0 || demo == count)
            return count;
        return KeepTakes(list, takes, count, pcTakes, rand() % 100 < DEMO_SCREAM_PERCENT);
    }

    int DropMisfiledTake(BYTE* list, BYTE* takes, int count) {
        int kept = 0;
        if (count == 1 && takes[0] == MISFILED_X_RAY_TAKE)
            takes[0] = RHINO_TWO_ONE_TAKE;
        for (int i = 0; i < count; ++i)
            if (takes[i] != MISFILED_X_RAY_TAKE)
                takes[kept++] = takes[i];
        list[CANDIDATE_COUNT] = (BYTE)(list[CANDIDATE_COUNT] - (count - kept));
        return kept;
    }

    int ChooseCallSign(const BYTE* bank, BYTE* list, BYTE* takes, int count, int pcTakes) {
        int unit = TakeTag(bank, takes[0], CALL_SIGN_UNIT);
        if (TakeTag(bank, takes[0], CALL_SIGN_LETTER) != SPORT_LETTER || unit >= MOST_UNITS)
            return count;

        WatchCallSigns();
        int zulu = DemoTakes(takes, count, pcTakes);
        if (gUnitNames[unit] == NAME_UNSET)
            gUnitNames[unit] = (BYTE)((zulu == count || (zulu > 0 && rand() % 100 < ZULU_PERCENT)) ? NAME_ZULU : NAME_X_RAY);
        if (zulu == 0 || zulu == count)
            return count;
        return KeepTakes(list, takes, count, pcTakes, gUnitNames[unit] == NAME_ZULU);
    }

    bool SportUnitActive() {
        const BYTE* soundAI = (const BYTE*)GameSoundAI();
        const BYTE* last = Hook::Read<const BYTE*>(soundAI, SOUND_AI_ACTORS_LAST);
        for (const BYTE* actor = Hook::Read<const BYTE*>(soundAI, SOUND_AI_ACTORS_FIRST); actor < last; actor += ACTOR_SIZE) {
            void* cop = Hook::Read<void*>(actor, ACTOR_COP);
            if (Hook::Read<int>(cop, CHARACTER_BATTALION) == SPORT_BATTALION && OnDuty(cop))
                return true;
        }
        return false;
    }

    bool SpeedoInKph() {
        void* profile = Hook::Read<void*>(Hook::Read<void*>((const void*)Hook::FE_DATABASE, 0), Hook::DATABASE_PROFILE);
        return Hook::Read<BYTE>(profile, PROFILE_SPEEDO_UNITS) == SPEEDO_KPH;
    }

    int DemoSpeedTake(const BYTE* bank, int band) {
        for (int take = PC_SPEED_TAKES; take < bank[BANK_TAKE_COUNT]; ++take)
            if (TakeTag(bank, take, SPEED_UNIT) == UNIT_MPH && TakeTag(bank, take, SPEED_BAND) == band)
                return take;
        return NO_TAKE;
    }

    int ChooseSpeed(const BYTE* bank, BYTE* list, BYTE* takes, int count) {
        if (DemoTakes(takes, count, PC_SPEED_TAKES) > 0)
            return KeepTakes(list, takes, count, PC_SPEED_TAKES, false);

        float mph = Hook::Read<float>(GameSoundAI(), SOUND_AI_PLAYER_SPEED);
        if (TakeTag(bank, takes[0], SPEED_BAND) != OVER_THE_LIMIT || mph < DEMO_LOWEST_MPH || mph >= PC_LOWEST_MPH || SpeedoInKph())
            return count;

        int take = DemoSpeedTake(bank, ((int)mph - DEMO_BAND_ZERO_MPH) / MPH_PER_BAND);
        if (take == NO_TAKE)
            return count;

        takes[0] = (BYTE)take;
        return KeepTakes(list, takes, count, PC_SPEED_TAKES, true);
    }

    int ChooseEMSCall(BYTE* list, BYTE* takes, int count, WORD voice) {
        takes[0] = takes[rand() % count];
        gEMSRequested = ((kEMSRequestTakes[voice] >> takes[0]) & 1) != 0;
        list[CANDIDATE_COUNT] = (BYTE)(list[CANDIDATE_COUNT] - (count - 1));
        return 1;
    }

    int __cdecl ChooseTakesHook(BYTE* list, void* event, BYTE* choice, void* item, void* params) {
        int count = ((ChooseTakesFunction)CHOOSE_TAKES)(list, event, choice, item, params);
        if (count < 1)
            return count;

        const BYTE* bank = *(const BYTE* const*)(*(const BYTE* const*)SPEECH_BANKS + *(const short*)(choice + CHOICE_BANK) * BANK_ENTRY_SIZE + BANK_ENTRY_HEADER);
        WORD sample = *(const WORD*)(bank + BANK_SAMPLE_ID);
        WORD voice = *(const WORD*)(bank + BANK_VOICE);
        BYTE* takes = list + CANDIDATES + choice[CHOICE_FIRST_CANDIDATE];
        if (voice >= MOST_VOICES)
            return count;
        if (sample == SAMPLE_INTERRUPT_RAM || sample == SAMPLE_INTERRUPT_RAM_HIGH)
            return ChooseScream(bank, list, takes, count, kPCScreamTakes[sample == SAMPLE_INTERRUPT_RAM_HIGH][voice]);
        if (sample == SAMPLE_SPEED)
            return ChooseSpeed(bank, list, takes, count);
        if (sample == SAMPLE_UPDATE_REQUEST && !SportUnitActive())
            return KeepTakes(list, takes, count, PC_UPDATE_REQUEST_TAKES, false);
        if (sample == SAMPLE_CALL_FOR_EV)
            return ChooseEMSCall(list, takes, count, voice);
        if (sample == SAMPLE_OWN_CALL_SIGN && voice == MISFILED_VOICE)
            count = DropMisfiledTake(list, takes, count);

        int pcTakes = PCCallSignTakes(sample, voice);
        return (pcTakes > 0) ? ChooseCallSign(bank, list, takes, count, pcTakes) : count;
    }

    void __cdecl PlaybackCompleteHook(void* event, bool playbackComplete) {
        int id = Hook::Read<int>(event, SPEECH_EVENT_ID);
        ((CompletionFunction)MANAGER_NOTIFY_COMPLETION)(event, playbackComplete);

        void* dispatch = Hook::Read<void*>(GameSoundAI(), SOUND_AI_DISPATCH);
        if (id == EVENT_CALL_FOR_EV && gEMSRequested && dispatch != NULL)
            ((Hook::VoidMethod)DISPATCH_EV_REPLY)(dispatch);
    }

    void __cdecl SpeechUpdateHook(float timestep) {
        ((UpdateFunction)MANAGER_UPDATE)(timestep);
        WatchRadio();
        WatchGasStationCall();
        WatchHeliDown();
        WatchUnitsDown();
        WatchArrest();
        WatchCallSigns();
    }

    void __cdecl ClearPlaybackHook(void) {
        if (gHolding)
            return;
        if (GetTickCount() - gSpeechRanAt < SPEECH_RUNNING_MS && ArrestSpeaking()) {
            gHolding = true;
            gReplyHeld = false;
            gHoldSince = GetTickCount();
            return;
        }
        ClearPlayback();
    }

    void __fastcall ArrestReplyHook(void* dispatch) {
        if (gHolding)
            gReplyHeld = true;
        else
            ArrestReply(dispatch);
    }

    __declspec(naked) void CollisionReactionStub() {
        __asm {
            mov  eax, esp
            push edi
            push dword ptr [eax + COLLISION_INFO_ON_STACK]
            push ebp
            call CollisionReaction
            add  esp, 12
            jmp  dword ptr [gCollisionDone]
        }
    }

    __declspec(naked) void UnsortedHitStub() {
        __asm {
            xor  edi, edi
            jmp  dword ptr [gCollisionGates]
        }
    }

    __declspec(naked) void ServiceDecisionStub() {
        __asm {
            test bl, bl
            jnz  play
            push ebp
            call EventCutsIn
            add  esp, 4
            test al, al
            jnz  play
            jmp  dword ptr [gServiceRequeue]
        play:
            jmp  dword ptr [gServicePlay]
        }
    }

    __declspec(naked) void HeliUpdateStub() {
        __asm {
            push ebp
            call HeliUpdate
            add  esp, 4
            ret
        }
    }

    __declspec(naked) void PerpBustedStub() {
        __asm {
            push esi
            call PerpBusted
            add  esp, 4
            ret
        }
    }

    bool CollisionHooks(bool write) {
        return Hook::Matches(ON_COLLISION_DONE, kDoneCode, sizeof(kDoneCode))
            && Hook::Branch(ON_COLLISION_REACTION, kReactionCode, sizeof(kReactionCode), Hook::OPCODE_JUMP, (const void*)&CollisionReactionStub, write);
    }

    bool HitHooks(bool write) {
        bool hooked = true;
        for (int i = 0; hooked && i < Hook::CountOf(kUnsortedHitExits); ++i)
            hooked = Hook::Redirect(kUnsortedHitExits[i], ON_COLLISION_DONE, (const void*)&UnsortedHitStub, write);
        return hooked;
    }

    bool ValidateHooks(bool write) {
        return Hook::Redirect(PREVALIDATE_POST_VALIDATE, MANAGER_POST_VALIDATE, (const void*)&PostValidateHook, write)
            && Hook::Redirect(GETNEXTEVENT_POST_VALIDATE, MANAGER_POST_VALIDATE, (const void*)&PostValidateHook, write);
    }

    bool CutInHooks(bool write) {
        return Hook::Matches(SERVICE_PLAY, kPlayCode, sizeof(kPlayCode)) && Hook::Matches(SERVICE_REQUEUE, kRequeueCode, sizeof(kRequeueCode))
            && Hook::Redirect(DEDUCE_PRE_VALIDATE, MANAGER_PRE_VALIDATE, (const void*)&PreValidateHook, write)
            && Hook::Redirect(SERVICE_SORT, SORT_EVENTS, (const void*)&SortCutInsHook, write)
            && Hook::Branch(SERVICE_DECISION, kDecisionCode, sizeof(kDecisionCode), Hook::OPCODE_JUMP, (const void*)&ServiceDecisionStub, write);
    }

    bool ArrestHooks(bool write) {
        return Hook::Redirect(NIS_CLEAR_SITE, MANAGER_CLEAR_PLAYBACK, (const void*)&ClearPlaybackHook, write)
            && Hook::Redirect(NIS_REPLY_SITE, DISPATCH_ARREST_REPLY, (const void*)&ArrestReplyHook, write)
            && Hook::Branch(PERP_BUSTED_SITE, kPerpBustedCode, sizeof(kPerpBustedCode), Hook::OPCODE_CALL, (const void*)&PerpBustedStub, write);
    }

    void Init() {
        srand(GetTickCount());
        if (!CollisionHooks(false))
            return;

        CollisionHooks(true);
        Hook::Branch(ON_COLLISION_BRAKING_GATE, kBrakingGateCode, sizeof(kBrakingGateCode), Hook::OPCODE_JUMP, (const void*)ON_COLLISION_BRAKING_PASS, true);
        if (HitHooks(false))
            HitHooks(true);
        Hook::Redirect(CHOOSE_TAKES_SITE, CHOOSE_TAKES, (const void*)&ChooseTakesHook, true);
        Hook::Redirect(PLAYBACK_COMPLETE_SITE, MANAGER_NOTIFY_COMPLETION, (const void*)&PlaybackCompleteHook, true);
        gCutInPatched = ValidateHooks(false) && ValidateHooks(true) && CutInHooks(false) && CutInHooks(true);
        Hook::Branch(GAS_STATION_CALL_SITE, kGasStationCallCode, sizeof(kGasStationCallCode), Hook::OPCODE_CALL, (const void*)&GasStationCall, true);
        Hook::Branch(HELI_UPDATE_SITE, kHeliUpdateCode, sizeof(kHeliUpdateCode), Hook::OPCODE_CALL, (const void*)&HeliUpdateStub, true);
        if (Hook::Redirect(SPEECH_UPDATE_SITE, MANAGER_UPDATE, (const void*)&SpeechUpdateHook, true) && ArrestHooks(false))
            ArrestHooks(true);
    }

}
