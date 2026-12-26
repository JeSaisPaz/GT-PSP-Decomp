/* GT PSP EBOOT 0x00253cb0 - leaf helper */
#include "r4u_st.h"

void fn_str_strecord_00253cb0(u32 *object, u32 value2, s32 value3, R4uObj_00253cb0_object4 *object4)
{
  R4uFrame_00253cb0 frame;
  u32 result;
  R4uObj_00253cb0_ptr *entry;
  (void) value2;
  if (value3 == 1)
  {
    r4u_callee_00253854(&frame.f_30, gt_ptr_from_u32(value2));
    if (frame.f_30 == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab7ec);
    }
    entry = GT_LOAD_P(R4uObj_00253cb0_ptr, object4->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab778);
    }
    result = GT_LOAD_FN(R4uVfn_00253cb0_1, GT_LOAD_P(R4uVt_00253cb0_ptr, entry->f_0)->f_3c)(entry);
    r4u_callee_00252784(frame.f_2c, frame.f_30, result);
    if (object != frame.f_2c)
    {
      r4u_callee_00257ad8(object, frame.f_2c[0]);
    }
    r4u_callee_002579ec(frame.f_2c);
    r4u_callee2_002579ec(&frame.f_30);
  }
  return;
}
