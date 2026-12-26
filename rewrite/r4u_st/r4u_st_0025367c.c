/* GT PSP EBOOT 0x0025367c - leaf helper */
#include "r4u_st.h"

u32 r4u_st_0025367c(u32 value, R4uObj_0025367c_object2 *object2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8)
{
  R4uFrame_0025367c frame;
  s32 state;
  state = GT_LOAD_FN(R4uVfn_0025367c_2, GT_LOAD_P(R4uVt_0025367c_object2, object2->f_0)->f_28)(object2, object2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7, fvalue8);
  if (state == 0)
  {
    r4u_callee_00274490(value, object2);
  }
  else
  {
    r4u_callee2_00252884(frame.f_20, object2);
    if (GT_LOAD_P(R4uObj_0025367c_obj1, frame.f_20[0]) == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab778);
    }
    GT_LOAD_FN(R4uVfn_0025367c_1, GT_LOAD_P(R4uVt_0025367c_obj1, GT_LOAD_P(R4uObj_0025367c_obj1, frame.f_20[0])->f_0)->f_c)(value, GT_LOAD_P(R4uObj_0025367c_obj1, frame.f_20[0]));
    r4u_callee_002579ec(frame.f_20);
  }
  return value;
}
