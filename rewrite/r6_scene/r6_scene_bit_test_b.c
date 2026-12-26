/* GT PSP EBOOT 0x00318140 - test a bit in a word. */
#include "r6_scene.h"

u32 r6_scene_bit_test_b(const u32 *word, u32 bit)
{
    return (*word & (1u << (bit & 31u))) != 0;
}
