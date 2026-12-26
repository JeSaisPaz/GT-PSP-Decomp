/* GT PSP EBOOT 0x002b04c0 - leaf helper */
#include "r5u_core.h"

void r5u_core_002b04c0(s32 *object, u32 value2, s32 value3, R5uObj_002b04c0_object4 *object4)
{
  R5uFrame_002b04c0 frame;
  s32 state;
  s32 word;
  R5uObj_002b04c0_ptr *entry;
  (void) value2;
  if (value3 == 1)
  {
    r5u_callee_002affc0(frame.f_28, gt_ptr_from_u32(value2));
    state = frame.f_28[0];
    if (frame.f_28[0] == 0)
    {
      r5u_callee_00257b7c(r5u_str_004afd40);
      entry = GT_LOAD_P(R5uObj_002b04c0_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(R5uObj_002b04c0_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      r5u_callee_00257b7c(r5u_str_004afd0c);
      word = 0;
    }
    else
    {
      (void) word;
    }
    GT_LOAD_FN(R5uVfn_002b04c0_1, GT_LOAD_P(R5uVt_002b04c0_ptr, entry->f_0)->f_c)(&frame.f_2c, entry);
    r5u_callee_002afdf8(state, &frame.f_2c);
    if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != r5u_arru8_00570fd0) && ((state = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
    {
      r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), frame.f_30);
    }
    if (object != frame.f_28)
    {
      r5u_callee2_00257ad8(object, frame.f_28[0]);
    }
    r5u_callee2_002579ec(frame.f_28);
  }
  return;
}
