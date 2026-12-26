/* GT PSP EBOOT 0x002a08e0 - leaf helper */
#include "r5u_core.h"

void r5u_core_002a08e0(u32 *object, s32 value2, R5uObj_002a08e0_object3 *object3)
{
  R5uFrame_002a08e0 frame;
  u32 result;
  s32 state;
  R5uObj_002a08e0_ptr *entry;
  if (value2 == 1)
  {
    entry = GT_LOAD_P(R5uObj_002a08e0_ptr, object3->f_0);
    if (entry == 0)
    {
      r5u_callee_00257b7c(r5u_str_004aecd4);
    }
    GT_LOAD_FN(R5uVfn_002a08e0_1, GT_LOAD_P(R5uVt_002a08e0_ptr, entry->f_0)->f_c)(&frame.f_2c, entry);
    result = r5u_callee_002a03cc(&frame.f_2c);
    r5u_callee_00293a6c(frame.f_28, result);
    if (object != frame.f_28)
    {
      r5u_callee_00257ad8(object, frame.f_28[0]);
    }
    r5u_callee_002579ec(frame.f_28);
    if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != r5u_arru8_00570fd0) && ((state = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
    {
      r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), frame.f_30);
    }
  }
  return;
}
