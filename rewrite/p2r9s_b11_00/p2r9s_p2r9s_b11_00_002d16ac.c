/* GT PSP EBOOT 0x002d16ac - leaf helper */
#include "p2r9s_b11_00.h"
void p2r9s_p2r9s_b11_00_002d16ac(Arg0Object_0d46e7 *value)
{
  u32 result;
  float value_f;
  value_f = value->f32_1c;
  result = value->u32_10;
  FUN_002dc520(GenMulF(value_f, value->f32_20), result);
  FUN_002dc620(GenMulF(value_f, value->f32_24), result);
  GT_LOAD_FN(FnPtr_002d16ac_gen_ptr_004dba84, gen_ptr_004dba84)(GenMulF(value->f32_14, 0.25f), result);
  fn_str_setpitch_002dc6b8(value->f32_18, result);
  return;
}
