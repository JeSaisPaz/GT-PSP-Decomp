/* GT PSP EBOOT 0x000eed98 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r2_rem_000eed98_op(float fvalue, GenObj_rem_arg1_a0ba63 *value2)
{
  GenObj_rem_000eed98_tmp *entry;
  u32 *handle;
  GenObj_rem_000eed98_ptr2 *entry2;
  u32 word;
  s32 word2;
  s32 state;
  s32 state2;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  if ((-1) < value2->f_8)
  {
    state2 = -1;
    word2 = (s32) value2->f_8;
    do
    {
      entry2 = ((void *)(((u8 *)(GT_LOAD_P(GenObj_rem_000eed98_ptr2, value2->f_4))) + ((word2 * 0x40))));
      word = entry2->f_0;
      entry = ((void *) value2) + (((u32) entry2->f_3) * 0x38);
      state = ((s32) (word << 0x13)) >> 0x13;
      fvalue5 = entry->f_5c;
      if ((entry2->f_2 & 0x20) == 0)
      {
        fvalue5 = GenNegF(fvalue5);
      }
      fvalue3 = (float) entry2->f_8;
      fvalue2 = fvalue3;
      if (fvalue3 < 1.0f)
      {
        fvalue2 = 1.0f;
      }
      fvalue4 = GenAddF((float) entry2->f_14, GenMulF(GenMulF(fvalue5, GenDivF(*((float *) (((float *)(void *)(((u8 *)(gen_arrfloat_00486364)) + (((entry2->f_2 & 7) * 4)))))), fvalue2)), fvalue));
      entry2->f_14 = fvalue4;
      fvalue3 = GenAddF(fvalue3, GenMulF(GenMulF(fvalue, entry->f_54), GenMulF((float) (*(u8 *) (void *) &entry2->f_1e), 0.0078125f)));
      entry2->f_8 = fvalue3;
      fvalue2 = GenAddF((float) entry2->f_c, GenMulF(GenMulF(fvalue, entry->f_60), GenMulF((float) ((u16) entry2->f_1c), -0.00390625f)));
      entry2->f_c = fvalue2;
      fvalue5 = GenAddF((float) entry2->f_18, GenMulF(entry->f_6c, GenMulF(fvalue, -9.81f)));
      entry2->f_18 = fvalue5;
      fvalue5 = GenAddF((float) entry2->f_24, GenMulF(fvalue, fvalue5));
      entry2->f_24 = fvalue5;
      if (360.0f < fvalue4)
      {
        fvalue4 = GenSubF(fvalue4, 360.0f);
        entry2->f_14 = fvalue4;
      }
      if (fvalue4 < 0.0f)
      {
        entry2->f_14 = GenAddF(fvalue4, 360.0f);
      }
      if ((fvalue2 <= 0.0f) || (GenAddF(GenAddF(fvalue5, GenMulF(fvalue3, 1.2071068f)), 0.0f) < ((float) entry2->f_2c)))
      {
        if (state2 < 0)
        {
          value2->f_8 = (s16) (((s32) (word << 0x13)) >> 0x13);
        }
        else
        {
          handle = ((void *)(((u8 *)(GT_LOAD_P(GenObj_rem_000eed98_ptr2, value2->f_4))) + ((state2 * 0x40))));
          *handle = ((*handle) & 0xffffe000) | ((((s32) (word << 0x13)) >> 0x13) & 0x1fffU);
        }
        entry2->f_0 = (entry2->f_0 & 0xffffe000) | (value2->f_a_u16 & 0x1fff);
        value2->f_a = (s16) word2;
      }
      else
      {
        state2 = word2;
      }
      word2 = state;
    }
    while ((-1) < state);
  }
  return;
}
