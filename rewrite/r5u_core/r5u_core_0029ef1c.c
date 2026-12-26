/* GT PSP EBOOT 0x0029ef1c - leaf helper */
#include "r5u_core.h"

void *r5u_core_0029ef1c(void *value, R5uObj_0029ef1c_object2 *object2)
{
  R5uFrame_0029ef1c frame;
  s32 state;
  R5uObj_0029ef1c_ptr *entry;
  entry = GT_LOAD_P(R5uObj_0029ef1c_ptr, object2->f_0);
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004aeb50);
  }
  GT_LOAD_FN(R5uVfn_0029ef1c_1, GT_LOAD_P(R5uVt_0029ef1c_ptr, entry->f_0)->f_c)(&frame.f_2c, entry);
  r5u_callee2_002692d4(frame.f_28, &frame.f_2c);
  r5u_callee2_00257a78(value, frame.f_28);
  r5u_callee_002579ec(frame.f_28);
  if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != r5u_arru8_00570fd0) && ((state = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
  {
    r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), frame.f_30);
  }
  return value;
}
