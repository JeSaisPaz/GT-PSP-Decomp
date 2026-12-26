/* GT PSP EBOOT 0x00363720 - leaf helper */
#include "p2r9g_b13_01.h"
float fn_str_hbinaryreader_00363720(float fvalue, float fvalue2)
{
  Frame_00363720 frame;
  u32 word;
  s32 state;
  s32 status;
  s32 *aux_ptr;
  u32 *temp_ptr;
  u32 result;
  u32 call_result;
  float value_f;
  float scale_f;
  u64 out_value;
  u64 status_value;
  u64 op_result;
  value_f = (float) fn_str_hbinaryreader_00367354(fvalue, fvalue2);
  status = gen_data_00492698;
  if ((gen_data_00492698 == (-1)) || ((state = FUN_0036acb0(fvalue2), state != 0)))
  {
    return value_f;
  }
  state = FUN_0036acb0(fvalue);
  scale_f = 0.0f;
  if (state != 0)
  {
    if (fvalue2 != 0.0f)
    {
      return value_f;
    }
    frame.slot_60 = 1;
    GT_STORE_P(frame.slot_5c , (void *) gen_arru8_004b1e74);
    frame.slot_40 = 0;
    out_value = FUN_0036cf28(fvalue);
    frame.slot_58 = out_value;
    frame.slot_50 = (u32) FUN_0036cf28(fvalue2);
    if (status == 2)
    {
      label_1:
      out_value = (((u64) gen_u64_004b261c) << 32) | ((u32) gen_data_004b2618);

      goto label_2;
    }
    goto label_3;
  }
  if (fvalue != 0.0f)
  {
    state = FUN_0036ac94(value_f);
    if (((state == 0) && ((state = FUN_0036ac94(fvalue), state != 0))) && ((state = FUN_0036ac94(fvalue2), state != 0)))
    {
      state = FUN_0036acb0(value_f);
      if (state != 0)
      {
        frame.slot_60 = 1;
        GT_STORE_P(frame.slot_5c , (void *) gen_arru8_004b1e74);
        frame.slot_40 = 0;
        frame.slot_58 = (u32) FUN_0036cf28(fvalue);
        frame.slot_50 = (u32) FUN_0036cf28(fvalue2);
        if (status == 0)
          goto label_4;
        out_value = FUN_0036d720(0, 0, 0, 0);
        if (status == 2)
        {
          frame.slot_48 = out_value;
          temp_ptr = (void *) FUN_00373d40();
          *temp_ptr = 0x21;
          out_value = frame.slot_48;
          goto label_2;
        }
        goto label_3;
      }
      frame.slot_60 = 3;
      GT_STORE_P(frame.slot_5c , (void *) gen_arru8_004b1e74);
      frame.slot_40 = 0;
      frame.slot_58 = (u32) FUN_0036cf28(fvalue);
      frame.slot_50 = (u32) FUN_0036cf28(fvalue2);
      word = gen_data_00492694;
      result = gen_data_00492690;
      if (status != 0)
      {
        GenStoreLE(&frame.slot_48, 0, 4, (u64) gen_u64_00492690);
        GenStoreLE(&frame.slot_48, 4, 4, (u64) gen_u64_00492694);
        if (fvalue < scale_f)
        {
          status_value = FUN_0036cf28(GenMulF(fvalue2, gen_fdata_004b22c4));
          call_result = (u32) (((u64) status_value) >> 0x20);
          op_result = FUN_0036a52c((s32) status_value, call_result);
          state = FUN_0036da08((s32) status_value, call_result, (s32) op_result, (s32) (((u64) op_result) >> 0x20));
          if (state != 0)
          {
            GenStoreLE(&frame.slot_48, 4, 4, (u64) (word ^ 0x80000000));
            GenStoreLE(&frame.slot_48, 0, 4, (u64) result);
          }
        }
        goto label_5;
      }
      GenStoreLE(&frame.slot_48, 0, 4, (u64) gen_u64_004b2620);
      GenStoreLE(&frame.slot_48, 4, 4, (u64) gen_u64_004b2624);
      if (fvalue < scale_f)
      {
        status_value = FUN_0036cf28(GenMulF(fvalue2, gen_fdata_004b22c4));
        result = (u32) (((u64) status_value) >> 0x20);
        op_result = FUN_0036a52c((s32) status_value, result);
        status = FUN_0036da08((s32) status_value, result, (s32) op_result, (s32) (((u64) op_result) >> 0x20));
        if (status != 0)
        {
          GenStoreLE(&frame.slot_48, 0, 4, (u64) gen_u64_004b2628);
          GenStoreLE(&frame.slot_48, 4, 4, (u64) gen_u64_004b262c);
        }
      }
      label_6:
      status = FUN_0036a524(&frame.slot_60);

      out_value = (((u64) ((u32) GenLoadLE(&frame.slot_48, 4, 4))) << 32) | ((u32) frame.slot_48);
      if (status != 0)
        goto label_2;
    }
    else
    {
      if (value_f != 0.0f)
      {
        return value_f;
      }
      state = FUN_0036ac94(fvalue);
      if (state == 0)
      {
        return value_f;
      }
      state = FUN_0036ac94(fvalue2);
      if (state == 0)
      {
        return value_f;
      }
      frame.slot_60 = 4;
      GT_STORE_P(frame.slot_5c , (void *) gen_arru8_004b1e74);
      frame.slot_40 = 0;
      frame.slot_58 = (u32) FUN_0036cf28(fvalue);
      frame.slot_50 = (u32) FUN_0036cf28(fvalue2);
      GenStoreLE(&frame.slot_48, 0, 4, (u64) 0);
      GenStoreLE(&frame.slot_48, 4, 4, (u64) 0);
      label_5:
      if (status != 2)
        goto label_6;

    }
    temp_ptr = (void *) FUN_00373d40();
    *temp_ptr = 0x22;
    out_value = (((u64) ((u32) GenLoadLE(&frame.slot_48, 4, 4))) << 32) | ((u32) frame.slot_48);
    goto label_2;
  }
  if (fvalue2 == 0.0f)
  {
    frame.slot_60 = 1;
    GT_STORE_P(frame.slot_5c , (void *) gen_arru8_004b1e74);
    frame.slot_40 = 0;
    frame.slot_58 = (u32) FUN_0036cf28(fvalue);
    frame.slot_50 = (u32) FUN_0036cf28(fvalue2);
    out_value = 0;
    if (status != 0)
      goto label_1;
    label_3:
    frame.slot_48 = out_value;

    status = FUN_0036a524(&frame.slot_60);
    out_value = frame.slot_48;
    if (status != 0)
      goto label_2;
  }
  else
  {
    state = FUN_0036ac94(fvalue2);
    if (state == 0)
    {
      return value_f;
    }
    if (scale_f <= fvalue2)
    {
      return value_f;
    }
    frame.slot_60 = 1;
    GT_STORE_P(frame.slot_5c , (void *) gen_arru8_004b1e74);
    frame.slot_40 = 0;
    frame.slot_58 = (u32) FUN_0036cf28(fvalue);
    frame.slot_50 = (u32) FUN_0036cf28(fvalue2);
    if (status == 0)
    {
      label_4:
      out_value = 0;

      goto label_3;
    }
    frame.slot_48 = ((((u64) gen_u64_00492694) << 32) | ((u32) gen_data_00492690)) ^ 0x8000000000000000;
    out_value = ((((u64) gen_u64_00492694) << 32) | ((u32) gen_data_00492690)) ^ 0x8000000000000000;
    if (status != 2)
      goto label_3;
  }
  temp_ptr = (void *) FUN_00373d40();
  *temp_ptr = 0x21;
  out_value = frame.slot_48;
  label_2:
  GenStoreLE(&frame.slot_48, 4, 4, (u64) ((u32) (out_value >> 0x20)));

  GenStoreLE(&frame.slot_48, 0, 4, (u64) ((u32) out_value));
  if (frame.slot_40 == 0)
  {
    value_f = (float) FUN_0036dec8((u32) frame.slot_48, (u32) GenLoadLE(&frame.slot_48, 4, 4));
    frame.slot_48 = out_value;
  }
  else
  {
    aux_ptr = (void *) FUN_7699_00373d40((u32) frame.slot_48);
    frame.slot_48 = out_value;
    *aux_ptr = frame.slot_40;
    value_f = (float) FUN_0036dec8((u32) frame.slot_48, (u32) GenLoadLE(&frame.slot_48, 4, 4));
  }
  return value_f;
}
