/* GT PSP EBOOT 0x002f49b4 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f49b4(GenObj_2c_g_arg0_ebf4d0 *object, GenObj_2c_g_arg1_c0ca79 *value2)
{
  GenObj_2c_g_002f49b4_tmp *entry;
  s32 word;
  if ((GT_LOAD_P(GenObj_2c_g_002f49b4_tmp, object->f_10) == 0) && (object->f_c != 0))
  {
    entry = gen_callee2_0034e814(0x8892, object->f_8 * ((u32) value2->f_19), object->f_c);
    GT_STORE_P(object->f_10 , entry);
  }
  if (GT_LOAD_P(GenObj_2c_g_002f49b4_tmp, object->f_1c) == 0)
  {
    word = 4;
    if (object->f_18 != 0)
    {
      if ((object->f_0 & 0x40) == 0)
      {
        word = 2;
      }
      entry = gen_callee2_0034e814(0x8893, word * object->f_14, object->f_18);
      GT_STORE_P(object->f_1c , entry);
    }
    entry = GT_LOAD_P(GenObj_2c_g_002f49b4_tmp, object->f_2c);
  }
  else
  {
    entry = GT_LOAD_P(GenObj_2c_g_002f49b4_tmp, object->f_2c);
  }
  gen_callee_0034f7b4(entry->f_30);
  return;
}
