/* GT PSP EBOOT 0x00148460 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_00148460(GenObj_r3_rows_arg0_a64408 *object, GenObj_r3_rows_arg1_a502cf *value2, s32 value3, u32 value4)
{
  GenFrame_00148460 frame;
  u8 *handle;
  u8 result;
  u16 state;
  s32 offset;
  u32 offset2;
  u8 state2;
  GenObj_r3_rows_00148460_tmp3 *entry;
  GenObj_r3_rows_00148460_ptr2 *entry2;
  u32 offset3;
  s32 gear;
  s32 idx;
  s32 count;
  s16 handle_val;
  GenObj_r3_rows_00148460_tmp5 *entry3;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  if (value2->f_120 == 0)
  {
    object->f_ce = ((u16) value2->f_bc) * 10;
  }
  else
  {
    object->f_ce = value2->f_120 * 10;
  }
  if (value2->f_bd == 0)
  {
    object->f_cc = ((u16) (*((u8 *) (((void *) (((void *) value2) + ((u32) value2->f_bf))) + 0xbf)))) * 100;
  }
  else
  {
    object->f_cc = ((u16) value2->f_bd) * 100;
  }
  state = (((u16) value2->f_be) * 100) + 200;
  if (((u16) object->f_cc) < state)
  {
    object->f_cc = state;
  }
  offset2 = (u32) value2->f_bf;
  entry = ((void *) value2) + ((s32) ((offset2 - 1) * 2));
  if (entry->f_d8 == 0)
  {
    entry->f_d8_u16 = *((u16 *) (((void *) (((void *) value2) + (offset2 * 2))) + 0xd4));
  }
  if (offset2 != 0)
  {
    offset3 = 0;
    entry2 = (void *) object;
    entry = (void *) value2;
    do
    {
      handle = ((void *) entry) + 0xc0;
      offset3 = offset3 + 1;
      entry = ((void *) entry) + 1;
      entry2->f_c = gt_fpu_mul((float) (((u32) (*handle)) * 100), 0.10471976f);
      entry2 = ((void *) entry2) + 4;
    }
    while (offset2 != offset3);
  }
  gear = value2->f_b;
  if (gear == 0)
  {
    fvalue2 = 1.0f;
    if (value2->f_10c == 0)
    {
      state = value2->f_10a;
    }
    else
    {
      fvalue2 = gt_fpu_mul((float) value2->f_10c, 0.01f);
      state = value2->f_10a;
    }
    fvalue5 = 1.0f;
    if (state == 0)
    {
      state = value2->f_108;
      goto label_1;
    }
    fvalue5 = gt_fpu_mul((float) state, 0.001f);
  }
  else
  {
    fvalue2 = gt_fpu_add(gt_fpu_mul(gt_fpu_div(gt_fpu_cvt_s_w(gear), 100.0f), gt_fpu_div((float) gen_u8_004da096, -100.0f)), 1.0f);
    fvalue5 = gt_fpu_add(gt_fpu_mul(gt_fpu_div(gt_fpu_cvt_s_w(gear), 100.0f), gt_fpu_div((float) gen_u8_004da097, 100.0f)), 1.0f);
  }
  state = value2->f_108;
  label_1:
  fvalue4 = *((float *) (((void *) (((void *) object) + ((offset2 * 2) * 2))) + 8));

  fvalue7 = 0.01f;
  fvalue3 = object->f_c;
  if (state != 0)
  {
    fvalue7 = gt_fpu_mul(gt_fpu_mul((float) state, 0.001f), 0.01f);
  }
  state2 = value2->f_7;
  if ((state2 != 0) && (state2 != 100))
  {
    fvalue7 = gt_fpu_mul(fvalue7, gt_fpu_div((float) state2, 100.0f));
  }
  state2 = value2->f_c;
  if (2 < state2)
  {
    state2 = 0;
  }
  fvalue8 = gt_fpu_mul(fvalue7, gt_fpu_div((float) gen_u8_004da095, 100.0f));
  frame.f_60 = value4;
  gen_callee_0015ca48(frame.f_70, state2, gen_u8_004da094);
  if (offset2 == 0)
  {
    result = value2->f_bf;
  }
  else
  {
    fvalue4 = gt_fpu_sub(fvalue4, fvalue3);
    fvalue5 = gt_fpu_sub(fvalue5, fvalue2);
    offset3 = 0;
    fvalue6 = 9.8f;
    entry2 = (void *) object;
    entry3 = (void *) value2;
    do
    {
      if (gear == 0)
      {
        fvalue = gt_fpu_mul(fvalue7, gt_fpu_add(fvalue2, gt_fpu_div(gt_fpu_mul(fvalue5, gt_fpu_sub(entry2->f_c, fvalue3)), fvalue4)));
        label_2:
        handle_val = entry3->f_d8;

      }
      else
      {
        fvalue = (float) gen_callee_0015cbe8(gt_fpu_div(gt_fpu_sub(entry2->f_c, fvalue3), fvalue4), frame.f_70, 0);
        fvalue = gt_fpu_mul(fvalue7, gt_fpu_add(fvalue2, gt_fpu_mul(fvalue, fvalue5)));
        if (fvalue < fvalue8)
        {
          fvalue = fvalue8;
          goto label_2;
        }
        handle_val = entry3->f_d8;
      }
      offset = (s32) handle_val;
      offset3 = offset3 + 1;
      entry3 = ((void *) entry3) + 2;
      if (offset < (-1))
      {
        offset = offset + 0x10000;
      }
      entry2->f_6c = gt_fpu_mul(fvalue, gt_fpu_mul(gt_fpu_cvt_s_w(offset), fvalue6));
      entry2 = ((void *) entry2) + 4;
    }
    while (offset2 != offset3);
    result = value2->f_bf;
  }
  gen_callee_00142734(object, result, ((void *) object) + 12, ((void *) object) + 108, 0, 0);
  fvalue2 = gt_fpu_mul(gt_fpu_mul((float) value2->f_ba, 0.1f), 9.8f);
  if (gen_u8_004da690 == '\0')
  {
    object->f_d0 = gt_fpu_div(fvalue2, *((float *) (((void *) (((void *) object) + ((((u32) value2->f_bf) * 2) * 2))) + 8)));
  }
  else
  {
    object->f_d0 = gt_fpu_mul(fvalue2, 0.9f);
  }
  gen_callee_00148294(value2, object, frame.f_60);
  if (object->f_0 < 1)
  {
    object->f_db = 0;
  }
  else
  {
    idx = 0;
    entry2 = (void *) object;
    do
    {
      handle_val = ((u16) value2->f_c0) * 100;
      fvalue2 = (float) gen_callee3_00148240(object, handle_val, handle_val, frame.f_70);
      fvalue5 = (float) gen_callee_00148178(object, handle_val, handle_val, frame.f_70);
      count = object->f_0;
      idx = idx + 1;
      value2 = (void *) (((u8 *) value2) + 1);
      entry2->f_6c = gt_fpu_mul(gt_fpu_div(fvalue2, fvalue5), entry2->f_6c);
      entry2 = (void *) (((u8 *) entry2) + 4);
    }
    while (idx < count);
    object->f_db = 0;
  }
  object->f_dc = 0;
  object->f_de = 0;
  if (0 < value3)
  {
    object->f_db = 1;
    offset2 = (u32) gen_data_004da510;
    object->f_e0 = gt_fpu_mul((float) offset2, 0.01f);
    object->f_dc = gt_fpu_div(gt_fpu_div(gt_fpu_mul(gt_fpu_mul(gt_fpu_mul(gt_fpu_cvt_s_w(value3), 9.8f), 716.2f), 6.2831855f), 60.0f), gt_fpu_add(gt_fpu_mul(gt_fpu_mul((float) offset2, 0.01f), -0.5f), 1.0f));
  }
  return;
}


