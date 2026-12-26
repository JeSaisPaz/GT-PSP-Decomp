/* GT PSP EBOOT 0x0025314c - leaf helper */
#include "r4u_st.h"

u32 r4u_st_0025314c(R4uObj_0025314c_object *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7)
{
  R4uFrame_0025314c frame;
  s32 state;
  u32 result;
  state = GT_LOAD_FN(R4uVfn_0025314c_2, GT_LOAD_P(R4uVt_0025314c_object, object->f_0)->f_28)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7);
  if (state == 0)
  {
    result = r4u_callee_00272db8(object, object);
  }
  else
  {
    r4u_callee2_00252884(frame.f_20, object);
    if (GT_LOAD_P(R4uObj_0025314c_obj1, frame.f_20[0]) == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab778);
    }
    result = GT_LOAD_FN(R4uVfn_0025314c_1, GT_LOAD_P(R4uVt_0025314c_obj1, GT_LOAD_P(R4uObj_0025314c_obj1, frame.f_20[0])->f_0)->f_38)(GT_LOAD_P(R4uObj_0025314c_obj1, frame.f_20[0]));
    r4u_callee_002579ec(frame.f_20);
  }
  return result;
}
