/* GT PSP EBOOT 0x000ba83c - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000ba83c_op(float fvalue, float value2, GenObj_rem_arg2_73e4af *object3)
{
  s32 offset;
  u32 offset2;
  GenObj_rem_000ba83c_tmp3 *entry;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  entry = GT_LOAD_P(GenObj_rem_000ba83c_tmp3, object3->f_24);
  offset = gen_callee2_000ada0c(object3->f_0);
  if ((offset - 2U) < 2)
  {
    fvalue5 = GT_LOAD_P(GenObj_rem_GenObjNest_000ba83c_1, object3->f_8)->f_6d0;
    fvalue4 = GT_LOAD_P(GenObj_rem_GenObjNest_000ba83c_1, object3->f_8)->f_6cc;
    fvalue5 = (float) gen_callee_00345d7c((fvalue4 * fvalue4) + (fvalue5 * fvalue5));
  }
  else
  {
    fvalue5 = GT_LOAD_P(GenObj_rem_GenObjNest_000ba83c_1, object3->f_8)->f_6c4;
  }
  fvalue2 = (float) gen_callee_000b7914(fvalue5, fvalue - gen_data_004df04c, 0.75f, value2);
  entry->f_28 = fvalue2;
  fvalue4 = fvalue;
  if ((((1 < ((u8) (entry->f_12 - 3U))) && ((offset2 = (u32) entry->f_a5, 1 < (offset2 - 2)))) && (offset2 != 9)) && (offset2 != 4))
  {
    fvalue4 = fvalue + 5.555556f;
  }
  if (fvalue2 == 0.0f)
  {
    if (fvalue4 < fvalue5)
    {
      if (GT_LOAD_P(GenObj_rem_GenObjNest_000ba83c_2, object3->f_14)->f_1 == '\0')
      {
        entry->f_2c = 1.0f;
      }
      else
      {
        fvalue3 = gen_callee_000b8e94(fvalue, object3);
        entry->f_2c = fvalue3;
      }
      fvalue5 = entry->f_28;
    }
    else
    {
      fvalue5 = entry->f_28;
    }
  }
  else
  {
    fvalue5 = entry->f_28;
  }
  if ((fvalue5 != 1.0f) && (fvalue5 != 0.0f))
  {
    entry->f_38 = 0xc;
  }
  return;
}
