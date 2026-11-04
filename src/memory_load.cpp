// Local cross-build: Clang's __try only covers calls, so the raw loads live in this separate file
// where the compiler cannot see they are plain loads. Do not inline or merge into memory.cpp.
#include <cstdint>
extern "C" {
uint8_t lm_load8(uintptr_t a) { return *reinterpret_cast<const volatile uint8_t*>(a); }
uint16_t lm_load16(uintptr_t a) { return *reinterpret_cast<const volatile uint16_t*>(a); }
uint32_t lm_load32(uintptr_t a) { return *reinterpret_cast<const volatile uint32_t*>(a); }
void lm_store32(uintptr_t a, uint32_t v) { *reinterpret_cast<volatile uint32_t*>(a) = v; }
uint64_t lm_load64(uintptr_t a) { return *reinterpret_cast<const volatile uint64_t*>(a); }
}
