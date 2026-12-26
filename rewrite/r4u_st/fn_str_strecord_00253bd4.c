/* GT PSP EBOOT 0x00253bd4 - leaf helper */
#include "r4u_st.h"

void fn_str_strecord_00253bd4(u32 *object, u32 value2, s32 value3, R4uObj_00253bd4_object4 *object4)
{
  R4uFrame_00253bd4 frame;
  R4uObj_00253bd4_ptr *entry;
  (void) value2;
  if (value3 == 1)
  {
    r4u_callee_00253854(&frame.f_2c, gt_ptr_from_u32(value2));
    if (frame.f_2c == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab7ec);
    }
    entry = GT_LOAD_P(R4uObj_00253bd4_ptr, object4->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab778);
    }
    GT_LOAD_FN(R4uVfn_00253bd4_1, GT_LOAD_P(R4uVt_00253bd4_ptr, entry->f_0)->f_5c)(frame.f_30, entry);
    r4u_callee3_00252630(frame.f_28, frame.f_2c, frame.f_30);
    if (object != frame.f_28)
    {
      r4u_callee_00257ad8(object, frame.f_28[0]);
    }
    r4u_callee_002579ec(frame.f_28);
    r4u_callee_00265d68(frame.f_30);
    r4u_callee2_002579ec(&frame.f_2c);
  }
  return;
}
