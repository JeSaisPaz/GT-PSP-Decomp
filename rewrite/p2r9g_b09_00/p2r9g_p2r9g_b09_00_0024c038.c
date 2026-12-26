/* GT PSP EBOOT 0x0024c038 - leaf helper */
#include "p2r9g_b09_00.h"
#include "../include/gt_div.h"
u32 p2r9g_p2r9g_b09_00_0024c038(u32 value, Arg1Object_cbeffd *object2, void *value3, u32 value4, s32 value5, u32 *object6)
{
  u32 state;
  u32 offset;
  (void) value;
  *object6 = 0x80460007;
  state = 0;
  if (object2 != 0)
  {
    state = object2->s32_8 - object2->s32_4;
    offset = value4 * value5;
    if (state < (value4 * value5))
    {
      offset = state;
    }
    FUN_32b2_fix723a25_00375a88(value3, ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object2->voidptr_0)) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, object2->voidptr_4)))), offset);
    state = gt_udiv(offset, value4);
    object2->s32_4 = offset + object2->s32_4;
    *object6 = 0;
  }
  return state;
}
