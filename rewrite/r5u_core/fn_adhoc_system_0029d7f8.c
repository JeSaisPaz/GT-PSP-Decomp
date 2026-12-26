/* GT PSP EBOOT 0x0029d7f8 - leaf helper */
#include "r5u_core.h"

void fn_adhoc_system_0029d7f8(u32 value, s32 value2, R5uObj_0029d7f8_object3 *object3)
{
  R5uFrame_0029d7f8 frame;
  s32 state;
  R5uObj_0029d7f8_ptr *entry;
  (void) value;
  if (value2 == 1)
  {
    entry = GT_LOAD_P(R5uObj_0029d7f8_ptr, object3->f_0);
    if (entry == 0)
    {
      r5u_callee_00257b7c(r5u_str_004ae8d0);
    }
    GT_LOAD_FN(R5uVfn_0029d7f8_1, GT_LOAD_P(R5uVt_0029d7f8_ptr, entry->f_0)->f_c)(frame.f_18, entry);
    r5u_callee_00381eb8(&frame.f_1c, GT_LOAD_P(u8, frame.f_18[0]), frame.f_1e);
    r5u_callee_00258eb8(r5u_str_004aea14, r5u_str_004aea78, 0xa3, r5u_str_0048bbdc, &frame.f_1c);
    if ((GT_LOAD_P(u8, frame.f_1c) + (-0xc)) != r5u_arru8_00570fd0)
    {
      state = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_1c) + (-4), 0xffffffff);
      if (state < 1)
      {
        r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_1c) + (-0xc), &frame.f_1f);
      }
    }
    if (((GT_LOAD_P(u8, frame.f_18[0]) + (-0xc)) != r5u_arru8_00570fd0) && ((state = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_18[0]) + (-4), 0xffffffff), state < 1)))
    {
      r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_18[0]) + (-0xc), &frame.f_20);
    }
  }
  return;
}
