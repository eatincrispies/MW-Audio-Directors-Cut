#include "Memory.hpp"
#include <string.h>

namespace {

    #define CODE_END                         0x00890000
    #define IMAGE_END                        0x009C7000
    #define OPCODE_NOP                       0x90
    #define OPCODE_TWO_BYTE                  0x0F
    #define OPCODE_NEAR_CONDITION            0x80
    #define OPCODE_CONDITION_MASK            0xF0
    #define BRANCH_SIZE                      5
    #define CONDITION_SIZE                   6
    #define MOST_BYTES                       16
    #define MOST_PATCHES                     32
    #define REL32(target, site, size)        ((int)((DWORD)(target) - ((site) + (size))))

    typedef void (__thiscall* VoidMethod)(void* object);
    typedef void (__thiscall* IntMethod)(void* object, int value);

    struct SavedPatch {
        DWORD  address;
        size_t length;
        BYTE   bytes[MOST_BYTES];
    };

    SavedPatch gSaved[MOST_PATCHES];
    int        gSavedCount = 0;

    bool Patch(DWORD address, const BYTE* expected, const BYTE* code, size_t length);
    void Write(DWORD address, const void* bytes, size_t length);

}

namespace Memory {

    bool Matches(DWORD address, const BYTE* bytes, size_t length) {
        __try {
            return memcmp((const void*)address, bytes, length) == 0;
        }
        __except (EXCEPTION_EXECUTE_HANDLER) {
            return false;
        }
    }

    bool PatchBranch(DWORD site, const BYTE* expected, size_t length, BYTE opcode, const void* target) {
        BYTE code[MOST_BYTES];
        if (length < BRANCH_SIZE || length > MOST_BYTES) return false;
        memset(code, OPCODE_NOP, length);
        code[0] = opcode;
        *(int*)(code + 1) = REL32(target, site, BRANCH_SIZE);
        return Patch(site, expected, code, length);
    }

    bool PatchCall(DWORD site, DWORD from, const void* to) {
        BYTE expected[BRANCH_SIZE] = { OPCODE_CALL };
        *(int*)(expected + 1) = REL32(from, site, BRANCH_SIZE);
        return PatchBranch(site, expected, BRANCH_SIZE, OPCODE_CALL, to);
    }

    bool PatchCondition(DWORD site, DWORD from, const void* to) {
        BYTE expected[CONDITION_SIZE] = { OPCODE_TWO_BYTE, Read<BYTE>((const void*)site, 1) };
        BYTE code[CONDITION_SIZE];
        if ((expected[1] & OPCODE_CONDITION_MASK) != OPCODE_NEAR_CONDITION) return false;
        *(int*)(expected + 2) = REL32(from, site, CONDITION_SIZE);
        memcpy(code, expected, CONDITION_SIZE);
        *(int*)(code + 2) = REL32(to, site, CONDITION_SIZE);
        return Patch(site, expected, code, CONDITION_SIZE);
    }

    bool PatchPointer(DWORD slot, DWORD expected, const void* target) {
        DWORD value = (DWORD)target;
        return Patch(slot, (const BYTE*)&expected, (const BYTE*)&value, sizeof(value));
    }

    int Patches() {
        return gSavedCount;
    }

    void Unpatch(int count) {
        while (gSavedCount > count) {
            SavedPatch& saved = gSaved[--gSavedCount];
            Write(saved.address, saved.bytes, saved.length);
        }
    }

    DWORD Method(void* object, DWORD slot) {
        DWORD table = Read<DWORD>(object, 0);
        return (table >= CODE_END && table < IMAGE_END) ? Read<DWORD>((const void*)table, slot) : 0;
    }

    void CallVirtual(void* object, DWORD slot) {
        DWORD method = Method(object, slot);
        if (method != 0) ((VoidMethod)method)(object);
    }

    void CallVirtualWith(void* object, DWORD slot, int value) {
        DWORD method = Method(object, slot);
        if (method != 0) ((IntMethod)method)(object, value);
    }

}

namespace {

    bool Patch(DWORD address, const BYTE* expected, const BYTE* code, size_t length) {
        if (gSavedCount >= MOST_PATCHES || !Memory::Matches(address, expected, length)) return false;
        SavedPatch& saved = gSaved[gSavedCount++];
        saved.address = address;
        saved.length = length;
        memcpy(saved.bytes, expected, length);
        Write(address, code, length);
        return true;
    }

    void Write(DWORD address, const void* bytes, size_t length) {
        DWORD oldProtect = 0;
        VirtualProtect((void*)address, length, PAGE_EXECUTE_READWRITE, &oldProtect);
        memcpy((void*)address, bytes, length);
        VirtualProtect((void*)address, length, oldProtect, &oldProtect);
        FlushInstructionCache(GetCurrentProcess(), (void*)address, length);
    }

}
