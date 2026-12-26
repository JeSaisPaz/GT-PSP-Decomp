/* GT PSP EBOOT 0x00253264 - leaf helper */
#include "r4u_st.h"

u64 r4u_st_00253264(R4uObj_00253264_object *object, u32 value2, u32 value3, u32 value4, u32 value5)
{
  R4uFrame_00253264 frame;
  s32 state;
  u64 result;
  state = GT_LOAD_FN(R4uVfn_00253264_2, GT_LOAD_P(R4uVt_00253264_object, object->f_0)->f_28)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5));
  if (state == 0)
  {
    result = r4u_callee_00272dc8(object, object);
  }
  else
  {
    r4u_callee2_00252884(frame.f_20, object);
    if (GT_LOAD_P(R4uObj_00253264_obj1, frame.f_20[0]) == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab778);
    }
    result = GT_LOAD_FN(R4uVfn_00253264_1, GT_LOAD_P(R4uVt_00253264_obj1, GT_LOAD_P(R4uObj_00253264_obj1, frame.f_20[0])->f_0)->f_40)(GT_LOAD_P(R4uObj_00253264_obj1, frame.f_20[0]));
    r4u_callee_002579ec(frame.f_20);
  }
  return result;
}
