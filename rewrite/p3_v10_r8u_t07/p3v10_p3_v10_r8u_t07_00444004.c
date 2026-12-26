/* GT PSP EBOOT 0x00444004 - leaf helper */
#include "p3_v10_r8u_t07.h"
Arg0Object_101555 *p3v10_p3_v10_r8u_t07_00444004(Arg0Object_101555 *object, Arg1Object_4c09b7 *object2, Arg2Object_4fca66 *object3)
{
  u8 word;
  s16 state;
  s32 offset;
  u32 value;
  s16 *aux_ptr;
  s32 status;
  s32 delta;
  aux_ptr = ((void *) object2) + 0xc;
  delta = object3->s32_c;
  state = FUN_00442d74(object3->u32_8, aux_ptr);
  status = (s32) state;
  object2->s32_4 = object2->s32_4 + (-1);
  if (delta == 0)
  {
    object2->s16_0 = state;
    if (status == (-1))
    {
      object2->s16_2 = state;
    }
    offset = ((s32) state) << 8;
  }
  else
  {
    FUN_00442dac(delta, status, aux_ptr, aux_ptr);
    offset = status << 8;
    if (status == (-1))
    {
      object2->s16_2 = ((s16) ((delta - GT_LOAD_P(LocalView_p3_v10_r8u_t07_NestedView_00444004_1, object2->ptr_8)->u32_0) >> 4)) * (-0x1111);
    }
  }
  status = 0;
  if ((-1) < state)
  {
    status = (GT_LOAD_P(LocalView_p3_v10_r8u_t07_NestedView_00444004_1, object2->ptr_8)->u32_0 + offset) + (state * (-0x10));
  }
  word = object3->u8_0;
  value = object3->u32_4;
  object->s32_8 = status;
  object->u8_0 = word;
  object->u32_4 = value;
  object->s32_c = delta;
  return object;
}
