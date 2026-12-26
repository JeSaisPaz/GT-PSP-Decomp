/* GT PSP EBOOT 0x0036283c - leaf helper */
#include "p2r9g_b13_00.h"
u64 p2r9g_p2r9g_b13_00_0036283c(u32 value, u32 value2, u32 value3, u32 value4)
{
  Frame_0036283c frame;
  u32 result;
  s32 state;
  s32 status;
  s32 *aux_ptr;
  u32 *temp_ptr;
  u32 call_result;
  u64 out_value;
  u64 status_value;
  u64 op_result;
  u64 computed;
  status_value = (((u64) value2) << 32) | ((u32) value);
  out_value = FUN_003645b0(value, value2, value3, value4);
  status = gen_data_00492698;
  call_result = (u32) (out_value >> 0x20);
  result = (u32) out_value;
  if ((gen_data_00492698 == (-1)) || ((state = FUN_0036a4fc(value3, value4), state != 0)))
  {
    return out_value;
  }
  state = FUN_0036a4fc(value, value2);
  frame.slot_58 = value;
  frame.slot_54 = value2;
  frame.slot_50 = value3;
  frame.slot_4c = value4;
  if (state != 0)
  {
    state = FUN_0036d980(value3, value4, 0, 0);
    if (state != 0)
    {
      return out_value;
    }
    frame.slot_60 = 1;
    GT_STORE_P(frame.slot_5c , (void *) gen_arru8_004b1e38);
    frame.slot_40 = 0;
    if (status == 2)
    {
      label_1:
      frame.slot_40 = 0;

      GT_STORE_P(frame.slot_5c , (void *) gen_arru8_004b1e38);
      frame.slot_60 = 1;
      frame.slot_48 = (((u64) gen_u64_004b25e4) << 32) | ((u32) gen_data_004b25e0);
      goto label_2;
    }
    goto label_3;
  }
  state = FUN_0036d980(value, value2, 0, 0);
  if (state != 0)
  {
    state = FUN_0036a27c(result, call_result);
    if (((state == 0) && ((state = FUN_0036a27c(value, value2), state != 0))) && ((state = FUN_0036a27c(value3, value4), state != 0)))
    {
      state = FUN_0036a4fc(result, call_result);
      if (state != 0)
      {
        frame.slot_60 = 1;
        GT_STORE_P(frame.slot_5c , (void *) gen_arru8_004b1e38);
        frame.slot_40 = 0;
        if (status == 0)
          goto label_4;
        status_value = FUN_0036d720(0, 0, 0, 0);
        if (status == 2)
        {
          frame.slot_48 = status_value;
          temp_ptr = (void *) FUN_00373d40();
          *temp_ptr = 0x21;
          goto label_2;
        }
        goto label_3;
      }
      frame.slot_60 = 3;
      GT_STORE_P(frame.slot_5c , (void *) gen_arru8_004b1e38);
      frame.slot_40 = 0;
      if (status != 0)
      {
        frame.slot_30 = gen_data_00492690;
        frame.slot_2c = gen_data_00492694;
        GenStoreLE(&frame.slot_48, 0, 4, (u64) gen_u64_00492690);
        GenStoreLE(&frame.slot_48, 4, 4, (u64) gen_u64_00492694);
        op_result = FUN_0036d394(value3, value4, gen_data_004b25f0, gen_data_004b25f4);
        result = (u32) (((u64) op_result) >> 0x20);
        state = FUN_0036dbd0(value, value2, 0, 0);
        if (state < 0)
        {
          computed = FUN_0036a52c((s32) op_result, result);
          state = FUN_0036da08((s32) op_result, result, (s32) computed, (s32) (((u64) computed) >> 0x20));
          if (state != 0)
          {
            GenStoreLE(&frame.slot_48, 4, 4, (u64) (frame.slot_2c ^ 0x80000000));
            GenStoreLE(&frame.slot_48, 0, 4, (u64) frame.slot_30);
          }
        }
        goto label_5;
      }
      GenStoreLE(&frame.slot_48, 0, 4, (u64) gen_u64_004b25e8);
      GenStoreLE(&frame.slot_48, 4, 4, (u64) gen_u64_004b25ec);
      op_result = FUN_0036d394(value3, value4, gen_data_004b25f0, gen_data_004b25f4);
      result = (u32) (((u64) op_result) >> 0x20);
      status = FUN_0036dbd0(value, value2, 0, 0);
      if (status < 0)
      {
        computed = FUN_0036a52c((s32) op_result, result);
        status = FUN_0036da08((s32) op_result, result, (s32) computed, (s32) (((u64) computed) >> 0x20));
        if (status != 0)
        {
          GenStoreLE(&frame.slot_48, 0, 4, (u64) gen_u64_004b25f8);
          GenStoreLE(&frame.slot_48, 4, 4, (u64) gen_u64_004b25fc);
        }
      }
      label_6:
      status = FUN_0036a524(&frame.slot_60);

      if (status != 0)
        goto label_2;
    }
    else
    {
      state = FUN_0036d980(result, call_result, 0, 0);
      if (state != 0)
      {
        return out_value;
      }
      state = FUN_0036a27c(value, value2);
      if (state == 0)
      {
        return out_value;
      }
      state = FUN_0036a27c(value3, value4);
      if (state == 0)
      {
        return out_value;
      }
      frame.slot_60 = 4;
      GT_STORE_P(frame.slot_5c , (void *) gen_arru8_004b1e38);
      frame.slot_40 = 0;
      GenStoreLE(&frame.slot_48, 0, 4, (u64) 0);
      GenStoreLE(&frame.slot_48, 4, 4, (u64) 0);
      label_5:
      if (status != 2)
        goto label_6;

    }
    temp_ptr = (void *) FUN_00373d40();
    *temp_ptr = 0x22;
    goto label_2;
  }
  state = FUN_0036d980(value3, value4, 0, 0);
  if (state == 0)
  {
    frame.slot_60 = 1;
    GT_STORE_P(frame.slot_5c , (void *) gen_arru8_004b1e38);
    frame.slot_40 = 0;
    status_value = 0;
    if (status != 0)
      goto label_1;
    label_3:
    frame.slot_48 = status_value;

    status = FUN_0036a524(&frame.slot_60);
    if (status != 0)
      goto label_2;
  }
  else
  {
    state = FUN_0036a27c(value3, value4);
    if (state == 0)
    {
      return out_value;
    }
    state = FUN_0036dbd0(value3, value4, 0, 0);
    if ((-1) < state)
    {
      return out_value;
    }
    frame.slot_60 = 1;
    GT_STORE_P(frame.slot_5c , (void *) gen_arru8_004b1e38);
    frame.slot_40 = 0;
    if (status == 0)
    {
      label_4:
      frame.slot_40 = 0;

      GT_STORE_P(frame.slot_5c , (void *) gen_arru8_004b1e38);
      frame.slot_60 = 1;
      status_value = 0;
      goto label_3;
    }
    frame.slot_48 = ((((u64) gen_u64_00492694) << 32) | ((u32) gen_data_00492690)) ^ 0x8000000000000000;
    status_value = ((((u64) gen_u64_00492694) << 32) | ((u32) gen_data_00492690)) ^ 0x8000000000000000;
    if (status != 2)
      goto label_3;
  }
  temp_ptr = (void *) FUN_00373d40();
  *temp_ptr = 0x21;
  label_2:
  if (frame.slot_40 != 0)
  {
    aux_ptr = (void *) FUN_00373d40();
    *aux_ptr = frame.slot_40;
  }

  return frame.slot_48;
}
