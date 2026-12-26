/* GT PSP EBOOT 0x00082ab0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00082ab0(GenObj_front_08_arg0_0adeba *object)
{
  u32 result;
  gen_callee_86b8b5_0007a1e0(object);
  GT_STORE_P(object->f_0 , gen_tbl_004bd6e8);
  result = gen_callee_be4eff_0035e344(800);
  gen_callee_ddd60d_00082814(result);
  object->f_c = result;
  return;
}
