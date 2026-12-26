/* GT PSP EBOOT 0x0031740c - tail thunk repacking an object's hword/bytes for FUN_003172f4 */
#include "p2r9_overlap_b.h"

/* Original (VA 0x08B1B40C):
 *   move v0,a0 ; lbu a2,3(a0) ; lbu a1,2(v0) ; j 0x08B1B2F4 ; lh a0,0(a0)
 * a0 = sext(hword +0), a1 = zext(byte +2), a2 = zext(byte +3); callee returns in v0.
 * It is a tail jump (j, not jal): the callee returns to this function's caller. */
s32 p2r9_overlap_b_0031740c(struct View_0031740c *obj)
{
    return FUN_003172f4((s32)obj->hword_0, (u32)obj->byte_2, (u32)obj->byte_3);
}
