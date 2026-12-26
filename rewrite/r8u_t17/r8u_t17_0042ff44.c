/* GT PSP EBOOT 0x0042ff44 - leaf helper */
#include "r8u_t17.h"

void r8u_t17_0042ff44(u32 value, u32 value2, GenObj_t17_arg2_c014c3 *object3)
{
  GenFrame_0042ff44 frame;
  s32 state;
  GenObj_t17_0042ff44_ptr *entry;
  (void) value;
  entry = GT_LOAD_P(GenObj_t17_0042ff44_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004af0b8);
  }
  GT_LOAD_FN(GenVfn_0042ff44_1, GT_LOAD_P(GenVt_0042ff44_ptr, entry->f_0)->f_c)(frame.f_1c, entry);
  gen_callee_0042ff1c(value2, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee3_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), frame.f_20);
  }
  return;
}
