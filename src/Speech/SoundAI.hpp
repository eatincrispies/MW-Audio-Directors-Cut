#pragma once

namespace EAXCop {

    enum Intensity {
        INTENSITY_NORMAL = 1,
        INTENSITY_HIGH   = 2
    };

    enum EVType {
        EV_MULTIPLE_UNITS_DOWN = 1,
        EV_HELI_DOWN           = 4
    };

    enum Subject {
        ABOUT_OTHER_UNIT = 1
    };

}

namespace SndStrmWrapper {

    enum RequestState {
        REQUEST_PLAYING = 2
    };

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

}

namespace SoundAI {

    enum PostValidateResult {
        POST_VALIDATE_KEEP  = 0,
        POST_VALIDATE_DITCH = 2
    };

    void Init();

}
