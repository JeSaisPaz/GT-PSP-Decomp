/* GT PSP EBOOT 0x00148a04 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_00148a04(GenObj_r3_rows_arg0_92f862 *object, GenObj_r3_rows_arg1_e2614b *object2, u32 value3)
{
  u16 word;
  s32 offset;
  u32 word2;
  u16 word3;
  u32 word4;
  GenObj_r3_rows_00148a04_ptr *entry;
  s32 offset2;
  s16 state;
  GenObj_r3_rows_00148a04_fval *entry2;
  GenObj_r3_rows_00148a04_fval2 *entry3;
  s32 state2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  offset = -1;
  state = object->f_0;
  word3 = 0;
  if (0 < state)
  {
    offset = 0;
    offset2 = 0;
    entry = (void *) object;
    do
    {
      state2 = ((gt_fpu_trunc_w(gt_fpu_div(gt_fpu_mul(entry->f_c, 60.0f), 6.2831855f)) + 0x32) / 100) * 100;
      if ((offset2 < 1) || ((*((s16 *) ((void *) ((((u8 *) object2) + (offset2 * 2)) + 0xe)))) < state2))
      {
        *((s16 *) ((void *) ((((u8 *) object2) + (offset2 * 2)) + 0x10))) = (s16) state2;
        offset2 = offset2 + 1;
        state = object->f_0;
      }
      offset = offset + 1;
      entry = ((void *) entry) + 4;
    }
    while (offset < state);
    offset = offset2 + (-1);
    word3 = (u16) offset2;
  }
  object2->f_e = word3;
  word4 = (u32) (*((s16 *) ((void *) ((((u8 *) object2) + (offset * 2)) + 0x10))));
  word2 = (u32) ((u16) object->f_cc);
  offset = (s32) object2->f_10;
  if (((s32) word2) < ((s32) word4))
  {
    word2 = word4;
  }
  object2->f_c = ((u16) object->f_cc);
  if (((s32) word2) < offset)
  {
    fvalue5 = 0.0f;
    word = 0;
    word3 = 0;
    fvalue4 = 0.0f;
  }
  else
  {
    fvalue4 = 0.0f;
    state2 = 0;
    offset2 = 0;
    fvalue5 = 0.0f;
    fvalue6 = 9.8f;
    entry2 = (void *) (&object2->f_10);
    entry3 = (void *) object2;
    do
    {
      fvalue2 = gt_fpu_mul(gt_fpu_cvt_s_w(offset), 0.10471976f);
      fvalue = gen_callee_00147f60(fvalue2, object, value3);
      fvalue2 = (float) gen_callee_00147ff4(fvalue, fvalue2, object);
      fvalue2 = gt_fpu_div(fvalue2, fvalue6);
      fvalue3 = gt_fpu_div(gt_fpu_mul(gt_fpu_cvt_s_w(offset), fvalue2), 716.2f);
      if (offset == entry2->f_0)
      {
        entry3->f_40 = fvalue3;
        entry2 = (void *) (((u8 *) entry2) + 2);
        entry3->f_a0 = fvalue2;
        entry3 = ((void *) entry3) + 4;
      }
      if (offset <= ((s32) ((u32) object2->f_c_u16)))
      {
        if (fvalue5 < fvalue2)
        {
          offset2 = offset;
          fvalue5 = fvalue2;
        }
        if (fvalue4 < fvalue3)
        {
          state2 = offset;
          fvalue4 = fvalue3;
        }
      }
      offset = offset + 100;
    }
    while (offset <= ((s32) word2));
    word = (u16) state2;
    word3 = (u16) offset2;
  }
  object2->f_a = word3;
  object2->f_0 = fvalue4;
  object2->f_8 = word;
  object2->f_4 = fvalue5;
  return;
}


