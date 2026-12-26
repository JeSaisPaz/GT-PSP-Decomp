/* GT PSP EBOOT 0x0021f838 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_21_0021f838(GenObj_save_21_arg0_ea7ea7 *value)
{
  if (value->f_58 != 0)
  {
    if (GT_LOAD_P(s32, value->f_5c) != 0)
    {
      gen_callee_46db78_002b7678(GT_LOAD_P(s32, value->f_5c));
      gen_callee_71f6f8_002b75f0(GT_LOAD_P(s32, value->f_5c));
      GT_STORE_P(value->f_5c , 0);
    }
    if (GT_LOAD_P(s32, value->f_60) != 0)
    {
      gen_callee_46db78_002b7678(GT_LOAD_P(s32, value->f_60));
      gen_callee_71f6f8_002b75f0(GT_LOAD_P(s32, value->f_60));
      GT_STORE_P(value->f_60 , 0);
    }
  }
  return;
}
