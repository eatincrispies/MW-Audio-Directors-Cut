#pragma once
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN64
#error AudioDirectorsCut is a 32-bit ASI
#endif

namespace Hook {

    enum Opcode  { OPCODE_CALL = 0xE8, OPCODE_JUMP = 0xE9, OPCODE_NOP = 0x90, OPCODE_TWO_BYTE = 0x0F, OPCODE_CONDITION = 0x80 };
    enum Address { CODE_END = 0x00890000, IMAGE_END = 0x009C7000, SOUND_AI = 0x00993CC8, SOUND_AI_PURSUIT = 0x130, FE_DATABASE = 0x0091CF90, DATABASE_PROFILE = 0x010 };

    typedef void (__thiscall* VoidMethod)(void* object);
    typedef void (__thiscall* IntArgMethod)(void* object, int value);
    typedef int  (__thiscall* IntMethod)(void* object);

    template <typename T, size_t N> int CountOf(const T (&)[N]) { return (int)N; }

    template <typename T> T Read(const void* base, DWORD offset) {
        T value = T();
        __try {
            if (base != NULL)
                value = *(const T*)((const BYTE*)base + offset);
        }
        __except (EXCEPTION_EXECUTE_HANDLER) {
        }
        return value;
    }

    bool Matches(DWORD address, const void* bytes, size_t length) {
        __try {
            return memcmp((const void*)address, bytes, length) == 0;
        }
        __except (EXCEPTION_EXECUTE_HANDLER) {
            return false;
        }
    }

    bool Write(DWORD address, const void* bytes, size_t length, bool write) {
        DWORD protect = 0;
        if (!write)
            return true;

        VirtualProtect((void*)address, length, PAGE_EXECUTE_READWRITE, &protect);
        memcpy((void*)address, bytes, length);
        VirtualProtect((void*)address, length, protect, &protect);
        FlushInstructionCache(GetCurrentProcess(), (void*)address, length);
        return true;
    }

    bool Branch(DWORD site, const BYTE* expected, size_t length, BYTE opcode, const void* target, bool write) {
        BYTE code[16];
        if (length < 5 || length > sizeof(code) || !Matches(site, expected, length))
            return false;

        memset(code, OPCODE_NOP, length);
        code[0] = opcode;
        *(int*)(code + 1) = (int)((DWORD)target - (site + 5));
        return Write(site, code, length, write);
    }

    bool Redirect(DWORD site, DWORD from, const void* to, bool write) {
        DWORD at = site + ((Read<BYTE>((const void*)site, 0) == OPCODE_TWO_BYTE) ? 2 : 1);
        BYTE opcode = Read<BYTE>((const void*)(at - 1), 0);
        int rel = (int)((DWORD)to - (at + 4));
        if ((at == site + 1) ? (opcode != OPCODE_CALL) : ((opcode & 0xF0) != OPCODE_CONDITION))
            return false;

        return Read<int>((const void*)at, 0) == (int)(from - (at + 4)) && Write(at, &rel, sizeof(rel), write);
    }

    bool Pointer(DWORD slot, DWORD from, const void* to, bool write) {
        DWORD value = (DWORD)to;
        return Read<DWORD>((const void*)slot, 0) == from && Write(slot, &value, sizeof(value), write);
    }

    DWORD Method(const void* object, DWORD slot) {
        DWORD table = Read<DWORD>(object, 0);
        return (table >= CODE_END && table < IMAGE_END) ? Read<DWORD>((const void*)table, slot) : 0;
    }

    void CallMethod(void* object, DWORD slot) {
        DWORD method = Method(object, slot);
        if (method != 0)
            ((VoidMethod)method)(object);
    }

    void CallMethodWith(void* object, DWORD slot, int value) {
        DWORD method = Method(object, slot);
        if (method != 0)
            ((IntArgMethod)method)(object, value);
    }

    int CallIntMethod(void* object, DWORD slot) {
        DWORD method = Method(object, slot);
        return (method != 0) ? ((IntMethod)method)(object) : 0;
    }

}
