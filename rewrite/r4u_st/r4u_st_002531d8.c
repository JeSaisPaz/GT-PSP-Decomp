/* GT PSP EBOOT 0x002531d8 - leaf helper */
#include "r4u_st.h"

u32 r4u_st_002531d8(R4uObj_002531d8_object *object, u32 value2, u32 value3, u32 value4, float fvalue5)
{
  R4uFrame_002531d8 frame;
  s32 state;
  u32 result;
  state = GT_LOAD_FN(R4uVfn_002531d8_2, GT_LOAD_P(R4uVt_002531d8_object, object->f_0)->f_28)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), fvalue5);
  if (state == 0)
  {
    result = r4u_callee_00272dc0(object, object);
  }
  else
  {
    r4u_callee2_00252884(frame.f_20, object);
    if (GT_LOAD_P(R4uObj_002531d8_obj1, frame.f_20[0]) == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab778);
    }
    result = GT_LOAD_FN(R4uVfn_002531d8_1, GT_LOAD_P(R4uVt_002531d8_obj1, GT_LOAD_P(R4uObj_002531d8_obj1, frame.f_20[0])->f_0)->f_3c)(GT_LOAD_P(R4uObj_002531d8_obj1, frame.f_20[0]));
    r4u_callee_002579ec(frame.f_20);
  }
  return result;
}
