/* GT PSP EBOOT 0x00137494 - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_00137494(GenObj_r3_rows_arg0_bb66e6 *value)
{
  u16 word;
  s32 offset;
  u8 word2;
  GenObj_r3_rows_00137494_tmp2 *entry;
  void *handle;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  entry = GT_LOAD_P(GenObj_r3_rows_00137494_tmp2, value->f_8);
  word = GT_LOAD_P(GenObj_r3_rows_GenObjNest_00137494_1, value->f_c)->f_23e;
  handle = &GT_LOAD_P(GenObj_r3_rows_GenObjNest_00137494_1, value->f_c)->gear_270[0];
  offset = gen_callee_0013ab40(handle);
  if (offset == 0)
  {
    fvalue3 = entry->f_584;
  }
  else
  {
    if (entry->f_590 < gt_fpu_mul((float) word, 0.10471976f))
    {
      entry->f_734_u8 = 0;
      entry->f_735_u8 = 0;
      return;
    }
    fvalue3 = entry->f_584;
  }
  if (fvalue3 <= 1.0f)
  {
    fvalue2 = entry->f_580;
  }
  else
  {
    fvalue3 = 1.0f;
    fvalue2 = entry->f_580;
  }
  fvalue2 = gt_fpu_div(fvalue2, gt_fpu_add(fvalue2, entry->f_57c));
  fvalue3 = gt_fpu_sub(fvalue3, fvalue2);
  fvalue4 = fvalue3;
  if (fvalue3 < 0.0f)
  {
    fvalue4 = gt_fpu_neg(fvalue3);
  }
  fvalue4 = gt_fpu_add(fvalue4, fvalue2);
  if (entry->f_5f9 != '\x01')
  {
    fvalue4 = gt_fpu_mul(fvalue4, 0.5f);
  }
  offset = gen_callee_0013ab40(handle);
  if (offset != 0)
  {
    fvalue4 = gt_fpu_mul(fvalue4, 0.5f);
  }
  fvalue = 0.0f;
  offset = gt_fpu_trunc_w(gt_fpu_mul(gt_fpu_mul(fvalue4, 127.0f), gen_data_004ee9f8));
  if (0x7f < offset)
  {
    offset = 0x7f;
  }
  entry->f_734 = (s8) (((s32) (offset + ((u32) entry->f_734_u8))) / 2);
  if (0.0f <= fvalue3)
  {
    fvalue = fvalue3;
  }
  fvalue3 = gt_fpu_sub(1.0f, gt_fpu_div(fvalue, gt_fpu_sub(1.0f, fvalue2)));
  fvalue3 = gt_fpu_mul(fvalue3, fvalue3);
  fvalue3 = gt_fpu_mul(fvalue3, fvalue3);
  fvalue3 = gt_fpu_mul(fvalue3, fvalue3);
  fvalue3 = gt_fpu_add(gt_fpu_mul(gt_fpu_sub(1.0f, gt_fpu_mul(fvalue3, fvalue3)), 0.6f), 0.4f);
  offset = gen_callee_0013ab40(handle);
  if (offset != 0)
  {
    fvalue3 = gt_fpu_mul(fvalue3, 0.5f);
  }
  offset = gt_fpu_trunc_w(gt_fpu_mul(gt_fpu_mul(fvalue3, 127.0f), gen_data_004ee9fc));
  if (0x7f < offset)
  {
    offset = 0x7f;
  }
  entry->f_735 = (s8) (((s32) (offset + ((u32) entry->f_735_u8))) / 2);
  offset = gt_fpu_trunc_w(gt_fpu_mul((float) entry->f_736, gen_data_004eea00));
  word2 = 0x7f;
  if (offset < 0x80)
  {
    word2 = (s8) offset;
  }
  entry->f_736 = word2;
  entry->f_5a0 = gt_fpu_mul(entry->f_5a0, gen_data_004eea04);
  return;
}


