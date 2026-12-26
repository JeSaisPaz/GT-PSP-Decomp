/* GT PSP EBOOT 0x001733d0 - leaf helper */
#include "p2r9g_b05_00.h"
void p2r9g_p2r9g_b05_00_001733d0(s32 value, Arg1Object_47f8da *value2, u32 value3)
{
  s8 offset;
  u32 word;
  u32 delta;
  u32 data_word;
  s8 *aux_ptr;
  u32 distance;
  u32 *temp_ptr;
  u32 state;
  float value_f;
  float scale_f;
  float ratio_f;
  delta = FUN_00173270(value, value2);
  value2 = (Arg1Object_47f8da *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) value2)) * 4));
  aux_ptr = (void *) (((u8 *) (((void *) value2) + value)) + 0x158);
  temp_ptr = (void *) gen_arru32_004da7a8;
  state = 0;
  distance = 0;
  do
  {
    data_word = *temp_ptr;
    word = distance & 0x1f;
    temp_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
    distance = distance + 1;
    if ((delta & data_word) != 0)
    {
      offset = *aux_ptr;
      state = state | (1 << word);
      *aux_ptr = offset + '\x01';
      if ('\x1e' < ((s8) (offset + '\x01')))
      {
        *aux_ptr = '\x1e';
      }
    }
    aux_ptr = (void *) (((u8 *) aux_ptr) + 1);
  }
  while (distance != 4);
  aux_ptr = (void *) (((u8 *) (((void *) value2) + value)) + 0x158);
  delta = 0;
  do
  {
    distance = delta & 0x1f;
    delta = delta + 1;
    if (((((((s32) state) >> distance) ^ 1U) & 1) != 0) && ((offset = *aux_ptr, *aux_ptr = offset + (-3), ((s8) (offset + (-3))) < '\0')))
    {
      *aux_ptr = '\0';
    }
    aux_ptr = (void *) (((u8 *) aux_ptr) + 1);
  }
  while (delta != 4);
  if (state == 0)
  {
    return;
  }
  value2 = ((void *) value2) + value;
  ratio_f = GenDivF((float) (((s32) value2->s8_159) - ((s32) value2->s8_158)), 30.0f);
  scale_f = GenDivF((float) (((s32) value2->s8_15b) - ((s32) value2->s8_15a)), 30.0f);
  value_f = GenSqrtF(GenAddF(GenMulF(ratio_f, ratio_f), GenMulF(scale_f, scale_f)));
  if (1.0f < value_f)
  {
    scale_f = GenDivF(scale_f, value_f);
    ratio_f = GenDivF(ratio_f, value_f);
  }
  FUN_001a6a94(GenMulF(ratio_f, 10.0f), GenMulF(scale_f, 10.0f), value3);
  return;
}
