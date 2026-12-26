/* GT PSP EBOOT 0x00253548 - leaf helper */
#include "r4u_st.h"
#include "../include/gt_fpu.h"

float r4u_st_00253548(R4uObj_00253548_object *object, u32 value2, u32 value3, u32 value4)
{
  R4uFrame_00253548 frame;
  s32 state;
  u32 result;
  state = GT_LOAD_FN(R4uVfn_00253548_2, GT_LOAD_P(R4uVt_00253548_object, object->f_0)->f_28)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4));
  if (state == 0)
  {
    result = gt_fpu_bits(r4u_callee_00272df8(object, object));
  }
  else
  {
    r4u_callee2_00252884(frame.f_30, object);
    if (GT_LOAD_P(R4uObj_00253548_obj1, frame.f_30[0]) == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab778);
    }
    result = gt_fpu_bits(GT_LOAD_FN(R4uVfn_00253548_1, GT_LOAD_P(R4uVt_00253548_obj1, GT_LOAD_P(R4uObj_00253548_obj1, frame.f_30[0])->f_0)->f_54)(GT_LOAD_P(R4uObj_00253548_obj1, frame.f_30[0])));
    r4u_callee_002579ec(frame.f_30);
  }
  return gt_fpu_from_bits(result);
}
