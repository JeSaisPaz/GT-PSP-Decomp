/* GT PSP EBOOT 0x0025341c - leaf helper */
#include "r4u_st.h"

u32 r4u_st_0025341c(R4uObj_0025341c_object *object, u32 value2, u32 value3, float fvalue4)
{
  R4uFrame_0025341c frame;
  s32 state;
  u32 result;
  state = GT_LOAD_FN(R4uVfn_0025341c_2, GT_LOAD_P(R4uVt_0025341c_object, object->f_0)->f_28)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), fvalue4);
  if (state == 0)
  {
    result = r4u_callee_00272de4(object, object);
  }
  else
  {
    r4u_callee2_00252884(frame.f_20, object);
    if (GT_LOAD_P(R4uObj_0025341c_obj1, frame.f_20[0]) == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab778);
    }
    result = GT_LOAD_FN(R4uVfn_0025341c_1, GT_LOAD_P(R4uVt_0025341c_obj1, GT_LOAD_P(R4uObj_0025341c_obj1, frame.f_20[0])->f_0)->f_4c)(GT_LOAD_P(R4uObj_0025341c_obj1, frame.f_20[0]));
    r4u_callee_002579ec(frame.f_20);
  }
  return result;
}
