/* GT PSP EBOOT 0x0013c328 - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_0013c328(GenObj_r3_rows_arg0_9c5b05 *object, GenObj_r3_rows_arg1_016e3b *value2, GenObj_r3_rows_arg2_9af7da *value3)
{
  u8 word;
  u8 word2;
  s32 state;
  u32 result;
  u8 *handle;
  GenObj_r3_rows_0013c328_tmp3 *entry;
  s8 state2;
  s8 state3;
  s8 state4;
  u32 result2;
  state4 = value2->f_6;
  entry = GT_LOAD_P(GenObj_r3_rows_0013c328_tmp3, object->f_8);
  result = object->f_0;
  state2 = value2->f_3;
  state3 = value2->f_2;
  state = gen_callee_0015758c(value3);
  if (state != 0)
  {
    state4 = '\0';
  }
  state = gen_callee_00149050(result);
  word = state2 != '\0';
  if (state != 0)
  {
    state2 = '\0';
    state3 = '\0';
  }
  gen_callee_001408ac(object, 3, (state == 0) && word);
  gen_callee_001408ac(object, 1, (s32) value3->f_1c4);
  result2 = gen_callee_00140418(value3);
  gen_callee_001408ac(object, 2, result2);
  gen_callee_001408ac(object, 5, (s32) value3->f_1ac);
  gen_callee_001408ac(object, 6, (s32) value3->f_1ad);
  gen_callee_001408ac(object, 4, (s32) value3->f_1ae);
  handle = &entry->f_7;
  entry->f_7 = 0;
  if (entry->f_3 != '\0')
  {
    return;
  }
  if (state3 != '\0')
  {
    entry->f_7 = 1;
  }
  if (state2 != '\0')
  {
    entry->f_7 = entry->f_7 | 4;
  }
  if (gen_u8_004da685 == 2)
  {
    if (state2 != '\0')
    {
      word2 = entry->f_7;
      goto label_1;
    }
  }
  else
    if (gen_u8_004da685 < 3)
  {
    if ((gen_u8_004da685 == 1) && (state3 != '\0'))
    {
      word2 = entry->f_7;
      label_1:
      entry->f_7 = word2 | 2;

    }
  }
  else
    if ((gen_u8_004da685 == 3) || ((gen_u8_004da685 == 4) && ((state = gen_callee_001459f8(value3), state != 0))))
  {
    word2 = entry->f_7;
    goto label_1;
  }
  if (state4 != '\0')
  {
    word2 = *handle;
    *handle = word2 | 8;
    if (state4 == '\x01')
    {
      *handle = word2 | 0x48;
      goto label_2;
    }
  }
  if (state4 == '\0')
  {
    return;
  }
  label_2:
  word2 = *handle;

  *handle = word2 | 0x10;
  if (state4 == '\x01')
  {
    *handle = word2 | 0x50;
  }
  return;
}
