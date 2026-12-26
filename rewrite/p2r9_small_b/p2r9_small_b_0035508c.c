/* GT PSP EBOOT 0x0035508c - install a GU display list (start/size/cursor/end), clear active word, writeback cache */
#include "p2r9_small_b.h"

void p2r9_small_b_0035508c(void *list, u32 size)
{
    GT_STORE_P(gen_ptr_00568e60 , (u8 *)list + size);   /* state+0x60: list end = start + size */
    GT_STORE_P(gen_ptr_00568e54 , list);                /* state+0x54: list start */
    gen_data_00568e58 = size;               /* state+0x58: list size */
    GT_STORE_P(gen_ptr_00568e5c , list);                /* state+0x5c: write cursor = start */
    GT_STORE_P(gen_ptr_005690d0 , 0);                   /* state+0x2d0 */

    if (gen_data_00568e64 != 0u) {
#if defined(__mips__)
        __asm__ volatile("sync");
#endif
        gen_callee_00476ad8();              /* sceKernelDcacheWritebackAll */
    }
}
