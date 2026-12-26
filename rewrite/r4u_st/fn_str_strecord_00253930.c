/* GT PSP EBOOT 0x00253930 - leaf helper */
#include "r4u_st.h"

void fn_str_strecord_00253930(u32 value, u32 value2, s32 value3, R4uObj_00253930_object4 *object4)
{
  R4uFrame_00253930 frame;
  R4uObj_00253930_ptr *entry;
  (void) value;
  (void) value2;
  if (value3 == 2)
  {
    r4u_callee_00253854(frame.f_2c, gt_ptr_from_u32(value2));
    if (frame.f_2c[0] == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab7ec);
    }
    entry = GT_LOAD_P(R4uObj_00253930_ptr, object4->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab778);
    }
    GT_LOAD_FN(R4uVfn_00253930_1, GT_LOAD_P(R4uVt_00253930_ptr, entry->f_0)->f_5c)(frame.f_30, entry);
    r4u_callee3_002525c0(frame.f_2c[0], frame.f_30, ((void *) object4) + 4);
    r4u_callee_00265d68(frame.f_30);
    r4u_callee2_002579ec(frame.f_2c);
  }
  return;
}
