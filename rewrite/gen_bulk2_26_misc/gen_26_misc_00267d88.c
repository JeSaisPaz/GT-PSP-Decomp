/* GT PSP EBOOT 0x00267d88 - leaf helper */
#include "gen_bulk2_26_misc.h"

u32 gen_26_misc_00267d88(u32 value, GenObj_26_misc_arg1_bee18e *object2, u32 value3)
{
  GenFrame_00267d88 frame;
  s32 state;
  GenFp_00267d88_ptr word;
  GenObj_26_misc_00267d88_ptr2 *entry;
  entry = GT_LOAD_P(GenObj_26_misc_00267d88_ptr2, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_arru8_004ac5d8);
  }
  word = GT_LOAD_FN(GenFp_00267d88_ptr, GT_LOAD_P(GenVt_00267d88_ptr2, entry->f_0)->f_9c);
  gen_callee2_00381eb8(&frame.f_2c, value3, frame.f_2f);
  gen_callee_002692d4(frame.f_28, &frame.f_2c);
  (*word)(value, entry, frame.f_28);
  gen_callee2_002579ec(frame.f_28);
  if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), &frame.f_30);
  }
  return value;
}
