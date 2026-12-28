/* GT PSP EBOOT 0x000a2de4 - true tail call to 0x000a2c80. */
#include "r2_tail_ops.h"

u32 r2_tail_000a2de4_op(GenTailObj_000a2de4 *value, u32 value2)
{
    u32 result = r2_tailcallee_000a2de4_000a2c80(value->f_0, gt_ptr_from_u32(value2));
#if !GT_GUEST_LAYOUT
    {
        /* Every car read from bytes comes through here: a save's, a replay's driver, a race's entries. A mod's car
         * (numbers from 0x4000, runtime/mod/tables/content.hpp) may have lost the colour they name in a later version
         * of its mod; the game has no car without that colour, and ends. It is the first colour then. */
        extern u32 FUN_0012e748(void *block, u32 colour); /* false, and nothing changed: the car has no such colour */
        u32 i;
        for (i = 0; i < 3u; ++i) {
            u8 *block = (u8 *)gt_ptr_from_u32(value->f_0) + 0x38 + i * 0x180; /* the code, the colour at +0x10 */
            const u32 key = ((const u32 *)block)[0];
            if (((const u32 *)block)[1] == 0u && key >= 0x4000u && key < 0xff00u && !FUN_0012e748(block, (u32)(s32)(s8)block[0x10]))
                (void)FUN_0012e748(block, 0u);
        }
    }
#endif
    return result;
}
