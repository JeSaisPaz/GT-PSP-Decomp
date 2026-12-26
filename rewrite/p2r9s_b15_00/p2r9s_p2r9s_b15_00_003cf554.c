/* GT PSP EBOOT 0x003cf554 - leaf helper */
#include "p2r9s_b15_00.h"
void p2r9s_p2r9s_b15_00_003cf554(Arg0Object_f89f99 *value, u32 value2, Arg2Object_ffb46c *value3)
{
  u32 result;
  u32 *aux_ptr;
  (void) value2;
  if ((value->u16_16 & 1) == 0)
  {
    return;
  }
  value3->s32_7334 = (s32) value->s8_15;
  aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_4);
  result = (value->u32_14 & 0x3ffff) >> 0x11;
  if (value->s32_c < 0)
  {
    FUN_002f6364(*aux_ptr, value3, result, aux_ptr);
    return;
  }
  FUN_002f6208(*aux_ptr, value3, result, value->s32_c, aux_ptr);
  return;
}
