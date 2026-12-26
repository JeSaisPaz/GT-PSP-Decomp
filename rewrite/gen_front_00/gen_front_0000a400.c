/* GT PSP EBOOT 0x0000a400 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_0000a400(float fvalue, GenObj_front_arg1_bb198a *value2)
{
  GenFrame_0000a400 frame;
  u8 word;
  s32 state;
  u32 word2;
  u32 offset;
  u32 state2;
  GenObj_front_0000a400_tmp5 *entry;
  u32 state3;
  float fvalue2;
  float fvalue3;
  entry = GT_LOAD_P(GenObj_front_0000a400_tmp5, value2->f_3c);
  if (entry == 0)
  {
    return;
  }
  gen_callee3_0016635c(entry, 0, 0, &frame.f_60, &frame.f_5c);
  frame.f_58[0] = 0.5f;
  frame.f_58[9] = 1.0f;
  frame.f_58[1] = 1.0f;
  frame.f_58[2] = 0.0f;
  frame.f_58[3] = 1.0f;
  frame.f_58[4] = 0.0f;
  frame.f_58[5] = 0.0f;
  frame.f_58[6] = 1.0f;
  frame.f_58[7] = 0.0f;
  frame.f_58[8] = 1.0f;
  state = gen_callee2_001d9c94(entry);
  if (state != 5)
  {
    entry->f_e8 = 5;
    gen_callee2_001da054(entry, 5);
    gen_callee2_001da1bc(entry, 5);
    gen_callee_001d6f74(frame.f_58[0], frame.f_58[1], entry, 0);
    gen_callee_001d6d9c(frame.f_58[0] * frame.f_60, frame.f_58[1] * frame.f_5c, entry, 0);
    gen_callee_001d6f74(frame.f_58[2], frame.f_58[3], entry, 1);
    gen_callee_001d6d9c(frame.f_58[2] * frame.f_60, frame.f_58[3] * frame.f_5c, entry, 1);
  }
  if (fvalue < 0.0f)
  {
    fvalue = 0.0f;
  }
  else
    if (2.0f <= fvalue)
  {
    fvalue2 = 180.0f;
    fvalue = 2.0f;
    goto label_1;
  }
  fvalue2 = fvalue * 90.0f;
  label_1:
  fvalue3 = 0.5f;

  if (fvalue < 0.5f)
  {
    state3 = 3;
    fvalue2 = (float) gen_callee_00345cc8(fvalue2 * 0.017453292f);
    frame.f_58[5] = 1.0f - (fvalue2 * 1.4142135f);
    frame.f_58[4] = frame.f_58[2];
  }
  else
    if (fvalue < 1.5f)
  {
    state3 = 4;
    fvalue2 = (float) gen_callee_003459b8(fvalue2 * 0.017453292f);
    frame.f_58[7] = frame.f_58[5];
    frame.f_58[6] = (1.0f - (fvalue2 * 1.4142135f)) * fvalue3;
  }
  else
  {
    state3 = 5;
    if (fvalue < 2.0f)
    {
      fvalue2 = (float) gen_callee_00345cc8(fvalue2 * 0.017453292f);
      frame.f_58[9] = 1.0f - (fvalue2 * 1.4142135f);
      frame.f_58[8] = frame.f_58[6];
    }
  }
  word = 2 < state3;
  offset = 2;
  do
  {
    word2 = offset;
    if (!word)
    {
      word2 = 0;
    }
    gen_callee_001d6f74(frame.f_58[word2 * 2], frame.f_58[(word2 * 2) + 1], entry, offset);
    state2 = offset + 1;
    gen_callee_001d6d9c(frame.f_58[word2 * 2] * frame.f_60, frame.f_58[(word2 * 2) + 1] * frame.f_5c, entry, offset);
    word = state2 < state3;
    offset = state2;
  }
  while (state2 != 5);
  return;
}
