#include "lib.hpp"

alignas(0x1000) u8 s_Heap[0x40000];

extern "C" void* __libnx_initheap(void) {
    return s_Heap;
}
