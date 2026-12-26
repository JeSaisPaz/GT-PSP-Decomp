/* GT PSP EBOOT 0x00351924 - pack a GU list command word: (id+0xb8)<<24 | two 5-bit width bytes */
#include "p2r9_small_b.h"

void p2r9_small_b_00351924(u32 object, u32 first_count, u32 second_count)
{
    u32 first_width = 32u - p2r9b_clz32(first_count - 1u);
    u32 second_width = 32u - p2r9b_clz32(second_count - 1u);
    u32 packed = ((object + 0xb8u) << 24)
               | ((second_width & 0xffu) << 8)
               | (first_width & 0xffu);

    *(u32 *)GT_LOAD_P(void, gen_ptr_00568e5c) = packed;
    GT_STORE_P(gen_ptr_00568e5c , (u8 *)GT_LOAD_P(void, gen_ptr_00568e5c) + 4);
}
