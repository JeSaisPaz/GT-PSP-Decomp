/* GT PSP EBOOT 0x0039337c - leaf helper */
#include "p2_b14_00.h"
s32 gen_p2_b14_00_0039337c(Arg0Object_fabc1a *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8)
{
  u32 state;
  s32 offset;
  state = GT_LOAD_FN(Vcall_0039337c_1, GT_LOAD_P(Vtable_0039337c_object, object->ptr_0)->ptr_20)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8);
  offset = 0;
  if (0x80 < state)
  {
    offset = GT_LOAD_FN(Vcall_0039337c_1, GT_LOAD_P(Vtable_0039337c_object, object->ptr_0)->ptr_20)(object, 0, 0, 0, 0, 0, 0.0f, 0.0f);
    offset = offset + (-0x80);
  }
  return offset;
}
