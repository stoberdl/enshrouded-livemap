#include "memory.h"

#include <windows.h>

extern "C" {
uint8_t lm_load8(uintptr_t);
uint16_t lm_load16(uintptr_t);
uint32_t lm_load32(uintptr_t);
uint64_t lm_load64(uintptr_t);
void lm_store32(uintptr_t, uint32_t);
}

namespace livemap {

// No C++ objects with destructors in these functions, so __try/__except is allowed.
bool read_u8(uintptr_t address, uint8_t& out) {
    __try {
        out = lm_load8(address);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

bool read_u16(uintptr_t address, uint16_t& out) {
    __try {
        out = lm_load16(address);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

bool read_u32(uintptr_t address, uint32_t& out) {
    __try {
        out = lm_load32(address);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

bool write_u32(uintptr_t address, uint32_t value) {
    __try {
        lm_store32(address, value);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

bool read_ptr(uintptr_t address, uintptr_t& out) {
    __try {
        out = static_cast<uintptr_t>(lm_load64(address));
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

bool read_u64(uintptr_t address, uint64_t& out) {
    __try {
        out = lm_load64(address);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

bool read_bytes(uintptr_t address, void* out, size_t size) {
    __try {
                uint8_t* dst = static_cast<uint8_t*>(out);
        for (size_t i = 0; i < size; ++i) dst[i] = lm_load8(address + i);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

}  // namespace livemap
