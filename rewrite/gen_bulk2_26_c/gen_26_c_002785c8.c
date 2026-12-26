/* GT PSP EBOOT 0x002785c8 - leaf helper */
#include "gen_bulk2_26_c.h"

void gen_26_c_002785c8(GenObj_26_c_arg0_5c10b8 *object, s32 *object2)
{
  u32 result;
  s32 state;
  GenFp_002785c8_ptr word;
  state = *object2;
  word = GT_LOAD_FN(GenFp_002785c8_ptr, GT_LOAD_P(GenVt_002785c8_object, object->f_0)->f_110);
  if (state == 0)
  {
    gen_callee_00257b7c(gen_str_004ad358);
  }
  result = gen_callee_00259444(state);
  (*word)(object, result, object2);
  return;
}
