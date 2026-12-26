/* GT PSP EBOOT 0x0014099c - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_0014099c(GenObj_r3_rows_arg0_516802 *value, s32 value2, s32 value3)
{
  u32 word;
  s32 state;
  u32 word2;
  u32 word3;
  GenObj_r3_rows_0014099c_tmp5 *entry;
  entry = GT_LOAD_P(GenObj_r3_rows_0014099c_tmp5, value->f_8);
  if ((0 < value2) && (value2 < 7))
  {
    state = (u32) gen_callee_001405d8(value, value2);
    entry = ((void *) entry) + (value2 + (-1));
    if (0 < state)
    {
      word = ((s32) entry->f_540) + (((s8) gen_arru8_004eeadf[value2]) * value3);
      if ((value2 + (-1)) == 1)
      {
        word3 = (u32) GT_LOAD_P(GenObj_r3_rows_GenObjNest_0014099c_1, value->f_c)->f_287;
        word2 = (u32) GT_LOAD_P(GenObj_r3_rows_GenObjNest_0014099c_1, value->f_c)->f_286;
      }
      else
      {
        word3 = (u32) ((s8) gen_arru8_004eeae7[value2]);
        word2 = (u32) ((s8) gen_arru8_004eeaef[value2]);
      }
      if (((s32) word) < ((s32) word2))
      {
      }
      else
      {
        word2 = word;
      }
      if (((s32) word) <= ((s32) word3))
      {
        word3 = word2;
      }
      entry->f_540 = (s8) word3;
    }
  }
  return;
}
