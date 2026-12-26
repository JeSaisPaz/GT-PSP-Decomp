/* GT PSP EBOOT 0x0007e44c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_0007e44c(GenObj_front_06_arg0_f526ad *value, u32 value2)
{
  s32 state;
  u32 word;
  GenObj_front_06_0007e44c_ptr *entry;
  if (((value->f_16f4 < 1) || ((entry = GT_LOAD_P(GenObj_front_06_0007e44c_ptr, value->f_4c), entry == 0))) || ((state = GT_LOAD_FN(GenVfn_0007e44c_1, GT_LOAD_P(GenVt_0007e44c_ptr, entry->f_0)->f_20)(entry, gt_ptr_from_u32(value2)), state == 0)))
  {
    word = 0;
  }
  else
  {
    value->f_16f4_u32 = 0;
    gen_callee_51d7bc_00067af8(value2);
    word = 1;
  }
  return word;
}
