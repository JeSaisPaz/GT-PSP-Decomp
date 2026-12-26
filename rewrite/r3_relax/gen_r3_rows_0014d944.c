/* GT PSP EBOOT 0x0014d944 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_0014d944(GenObj_r3_rows_arg0_9db087 *object, GenObj_r3_rows_arg1_3cb64f *object2)
{
  GenObj_r3_rows_0014d944_ptr *entry;
  u8 state;
  GenObj_r3_rows_0014d944_ptr2 *entry2;
  u32 state2;
  GenObj_r3_rows_0014d944_ptr3 *entry3;
  s32 offset;
  float fvalue;
  float fvalue2;
  if (((object2->f_3 == 0) || (object2->f_4 == 0)) || (object2->f_4 == 100))
  {
    object->f_8 = 1.0f;
    object->f_0 = 0;
    object->f_4 = 1.0f;
  }
  else
  {
    object->f_0 = 1;
    state = object2->f_4;
    object->f_4 = gt_fpu_div((float) state, 100.0f);
    if (object2->f_5 == 0)
    {
      object->f_8 = gt_fpu_div((float) state, 100.0f);
    }
    else
    {
      object->f_8 = gt_fpu_div((float) object2->f_5, 100.0f);
    }
  }
  if (object2->f_2 == 0)
  {
    object->f_c = 0;
  }
  else
  {
    if (object2->f_0_u16 != 0)
    {
      object->f_c = 1;
      object->f_10 = gt_fpu_div((float) object2->f_0, 1000.0f);
      object->f_14 = gt_fpu_mul((float) object2->f_1, 0.02777778f);
      goto label_1;
    }
    object->f_c = 0;
  }
  object->f_10 = 0;
  object->f_14 = 0;
  label_1:
  object->f_18 = 0;

  object->f_1c = 0;
  object->f_20 = 0;
  object->f_24 = 0;
  state = object2->f_6;
  if (state == 0)
  {
    state = object2->f_7;
  }
  else
  {
    object->f_18 = 1;
    object->f_1c = gt_fpu_mul((float) state, 0.01f);
    state = object2->f_7;
  }
  if (state == 0)
  {
    state = object2->f_8;
  }
  else
  {
    object->f_18 = 1;
    object->f_20 = gt_fpu_mul((float) state, 0.01f);
    state = object2->f_8;
  }
  if (state == 0)
  {
    state = object2->f_9;
  }
  else
  {
    object->f_18 = 1;
    object->f_24 = gt_fpu_mul((float) state, 0.01f);
    state = object2->f_9;
  }
  object->f_28 = (u32) state;
  object->f_2c = gt_fpu_mul((float) object2->f_a, 0.01f);
  object->f_30 = gt_fpu_mul((float) object2->f_b, 0.01f);
  object->f_34 = (u32) object2->f_c;
  object->f_38 = gt_fpu_mul((float) object2->f_d, 0.01f);
  object->f_3c = gt_fpu_mul((float) object2->f_e, 0.01f);
  object->f_40 = object2->f_2e != 0;
  object->f_44 = (float) object2->f_2f;
  object->f_48 = (float) object2->f_30;
  object->f_4c = (float) object2->f_31;
  object->f_5c = gt_fpu_mul((float) (((u32) object2->f_34) * 10), 0.1f);
  object->f_60 = gt_fpu_mul((float) (((u32) object2->f_35) * 10), 0.1f);
  if (object2->f_33 == 0)
  {
    object->f_50 = 0;
  }
  else
    if (object2->f_32 < object2->f_33)
  {
    object->f_50 = 1;
  }
  else
  {
    object->f_50 = 0;
  }
  offset = 0;
  object->f_54 = gt_fpu_mul((float) (((u32) object2->f_32) * 10), 0.2777778f);
  object->f_58 = gt_fpu_mul((float) (((u32) object2->f_33) * 10), 0.2777778f);
  entry2 = (void *) object;
  entry3 = (void *) object2;
  do
  {
    offset = offset + 1;
    entry2->f_70 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) entry3->f_3c), 0.017453292f);
    entry2->f_78 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) entry3->f_40), 0.017453292f);
    entry = ((void *) entry3) + 0x44;
    entry3 = ((void *) entry3) + 2;
    entry2->f_80 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) entry->f_0), 0.017453292f);
    entry2 = ((void *) entry2) + 4;
  }
  while (offset != 2);
  object->f_64 = 1;
  state2 = (u32) object2->f_3a;
  if (object2->f_3b <= state2)
  {
    object->f_64 = 0;
    state2 = (u32) object2->f_3a;
  }
  offset = 0;
  object->f_68 = gt_fpu_mul((float) (state2 * 10), 0.2777778f);
  object->f_6c = gt_fpu_mul((float) (((u32) object2->f_3b) * 10), 0.2777778f);
  entry2 = (void *) object;
  entry3 = (void *) object2;
  do
  {
    offset = offset + 1;
    entry2->f_88 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) entry3->f_48), 0.017453292f);
    entry2->f_90 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) entry3->f_4c), 0.017453292f);
    entry = ((void *) entry3) + 0x50;
    entry3 = ((void *) entry3) + 2;
    entry2->f_98 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) entry->f_0), 0.017453292f);
    entry2 = ((void *) entry2) + 4;
  }
  while (offset != 2);
  object->f_a0 = (u32) gen_u8_004da23d;
  offset = 0;
  object->f_a4 = gt_fpu_mul((float) (((u32) gen_u8_004da3ff) * 0xf), 0.017453292f);
  object->f_a8 = object2->f_10 != 0;
  object->f_a9 = object2->f_11 != 0;
  entry2 = (void *) object;
  do
  {
    fvalue2 = 1.0f;
    object->f_ac = gt_fpu_mul((float) object2->f_14, 0.01f);
    object->f_b4 = gt_fpu_mul((float) object2->f_16, 0.01f);
    object->f_bc = gt_fpu_mul((float) object2->f_18, 0.01f);
    object->f_c4 = gt_fpu_mul((float) object2->f_1a, 0.01f);
    object->f_cc = gt_fpu_mul((float) object2->f_1c, 0.01f);
    object->f_d4 = gt_fpu_mul((float) object2->f_1e, 0.01f);
    object->f_dc = gt_fpu_mul((float) object2->f_20, 0.01f);
    object->f_e4 = gt_fpu_mul((float) object2->f_22, 0.01f);
    object->f_ec = gt_fpu_mul((float) object2->f_24, 0.01f);
    object->f_f4 = gt_fpu_mul((float) object2->f_26, 0.01f);
    state = object2->f_28;
    if (state == 0)
    {
      entry2->f_fc = 0;
      object->f_100 = 0;
      object->f_108 = 0;
    }
    else
    {
      entry2->f_fc = 1;
      if (state < 100)
      {
        fvalue2 = gt_fpu_mul((float) state, 0.01f);
      }
      object->f_100 = fvalue2;
      fvalue = 1.0f;
      state = object2->f_2a;
      if (state == 0)
      {
        object->f_108 = fvalue2;
      }
      else
      {
        if (state < 100)
        {
          fvalue = gt_fpu_mul((float) state, 0.01f);
        }
        object->f_108 = fvalue;
      }
    }
    offset = offset + 1;
    object2 = ((void *) object2) + 1;
    object = ((void *) object) + 4;
    entry2 = ((void *) entry2) + 1;
  }
  while (offset != 2);
  return;
}


