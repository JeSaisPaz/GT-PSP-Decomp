/* GT PSP EBOOT 0x00267e64 - leaf helper */
#include "gen_bulk2_26_misc.h"

u32 gen_26_misc_00267e64(GenObj_26_misc_arg0_9884e7 *object, u32 value2)
{
  GenFrame_00267e64 frame;
  u32 result;
  s32 state;
  GenFp_00267e64_ptr word;
  GenObj_26_misc_00267e64_ptr2 *entry;
  entry = GT_LOAD_P(GenObj_26_misc_00267e64_ptr2, object->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_arru8_004ac5d8);
  }
  word = GT_LOAD_FN(GenFp_00267e64_ptr, GT_LOAD_P(GenVt_00267e64_ptr2, entry->f_0)->f_98);
  gen_callee2_00381eb8(&frame.f_2c, value2, frame.f_2f);
  gen_callee_002692d4(frame.f_28, &frame.f_2c);
  result = (*word)(entry, frame.f_28);
  gen_callee2_002579ec(frame.f_28);
  if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), &frame.f_30);
  }
  return result;
}
