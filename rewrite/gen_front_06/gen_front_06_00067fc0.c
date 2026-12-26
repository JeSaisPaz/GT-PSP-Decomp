/* GT PSP EBOOT 0x00067fc0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00067fc0(GenObj_front_06_arg0_16e048 *value)
{
  GenObj_front_06_00067fc0_tmp *entry;
  gen_callee_c15b42_000794e4(((void *) GT_LOAD_P(GenObj_front_06_00067fc0_tmp, value->f_4)) + 0x88);
  entry = gen_callee_662fa9_000679a4(value, gen_tbl_0049b6c0, gen_str_0049b6b4);
  if (entry != 0)
  {
    gen_callee_53578f_0006a088(entry);
  }
  entry = gen_callee_662fa9_000679a4(value, gen_tbl_0049b6bc, gen_str_0049b6b4);
  if (entry != 0)
  {
    gen_callee_e080eb_0006abd0(entry);
  }
  gen_callee_79ba5f_00067f44(value, gen_tbl_0049b6c4);
  gen_callee_79ba5f_00067f44(value, gen_tbl_0049b6c8);
  gen_callee_79ba5f_00067f44(value, gen_arru8_0049b6cc);
  gen_callee_79ba5f_00067f44(value, gen_arru8_0049b6d0);
  gen_callee_79ba5f_00067f44(value, gen_tbl_0049b6d4);
  gen_callee_79ba5f_00067f44(value, gen_arru8_0049b6d8);
  entry = GT_LOAD_P(GenObj_front_06_00067fc0_tmp, value->f_4);
  if (entry->f_158 == 0)
  {
    gen_callee_e93bef_00067c14(value);
    entry = GT_LOAD_P(GenObj_front_06_00067fc0_tmp, value->f_4);
  }
  entry->f_158_u32 = 5;
  return;
}
