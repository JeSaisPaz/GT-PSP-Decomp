/* GT PSP EBOOT 0x00241330 - leaf helper */
#include "r4u_adhoc.h"

void r4u_adhoc_00241330(u32 value, u32 value2, s32 value3, R4uObj_00241330_object4 *object4)
{
  R4uFrame_00241330 frame;
  s32 state;
  R4uObj_00241330_ptr *entry;
  (void) value;
  if (0 < value3)
  {
    entry = GT_LOAD_P(R4uObj_00241330_ptr, object4->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004a9df4);
    }
    GT_LOAD_FN(R4uVfn_00241330_1, GT_LOAD_P(R4uVt_00241330_ptr, entry->f_0)->f_c)(frame.f_18, entry);
    r4u_callee2_002409b8(&frame.f_1c, value2);
    if (frame.f_1c == 0)
    {
      r4u_callee_00257b7c(r4u_str_004a9e28);
    }
    r4u_callee_00240710(frame.f_1c, GT_LOAD_P(u8, frame.f_18[0]));
    r4u_callee2_002579ec(&frame.f_1c);
    if (((GT_LOAD_P(u8, frame.f_18[0]) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_18[0]) + (-4), 0xffffffff), state < 1)))
    {
      r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_18[0]) + (-0xc), frame.f_20);
    }
  }
  return;
}
