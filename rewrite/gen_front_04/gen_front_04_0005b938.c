/* GT PSP EBOOT 0x0005b938 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005b938(GenObj_front_04_arg0_adcb77 *value, s32 value2, void *value3, u32 value4, s32 value5, u32 value6_word, u32 value7_word)
{
  u8 value6 = (u8) value6_word;
  u8 value7 = (u8) value7_word;
  s8 state;
  s32 word;
  s32 state2;
  u8 result;
  GenObj_front_04_0005b938_tmp3 *entry;
  s32 offset;
  word = value5 >> 0x1f;
  if ((-word) != 0)
  {
    value5 = 0;
  }
  offset = 0;
  entry = ((void *) (((void *) value) + (value2 * 0x50))) + 0x4120;
  do
  {
    state2 = gen_callee_9dc75a_000d298c(value->f_5ac);
    if (0 < state2)
    {
      gen_callee_f33681_00093130(value3, state2);
    }
    state2 = gen_callee_9c2f7d_000937d4(value3);
    if (state2 != (-1))
    {
      gen_callee_1378ba_0009315c(value3, value6);
      gen_callee_89f782_000935b4(value3, -word);
      state2 = gen_callee_3d0141_000d0d9c(((void *) GT_LOAD_P(void, value->f_5ac_ptr)) + 4);
      if (state2 == 1)
      {
        if (value2 == 2)
        {
          gen_callee_89f782_000935b4(value3, 1);
        }
        state = entry->f_4;
      }
      else
      {
        state = entry->f_4;
      }
      result = value7;
      if (state != (-1))
      {
        result = *((u8 *) (((void *) (((void *) value) + (state * 0x50))) + 0x4138));
      }
      gen_callee_2499ac_00059f24(value, value2, value4, value3, offset, result);
    }
    offset = offset + 1;
    entry = ((void *) entry) + 1;
    value3 = ((void *) value3) + 0x30;
  }
  while (offset != 2);
  gen_callee_c44334_000f4a84(value->f_5b4, value2, value5);
  return;
}
