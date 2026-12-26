/* GT PSP EBOOT 0x002e90ac - leaf helper */
#include "p2r4_b11_00.h"
u32 fn_sgxpsp_002e90ac(u32 value, Arg1Object_629c1b *object2)
{
  Frame_002e90ac frame;
  s8 state;
  s32 status;
  s32 mode;
  u32 result;
  s8 *aux_ptr;
  LocalView_p2r4_b11_00_002e90ac_tmp4 *object_ptr;
  (void) value;
  object_ptr = GT_LOAD_P(LocalView_p2r4_b11_00_002e90ac_tmp4, object2->ptr_0);
  if (object_ptr->s32_10 == 0)
  {
    label_1:
    if ((gen_data_004dbb3c & 4) != 0)
    {
      result = sceKernelGetThreadStackFreeSize_00476a28(0);
      FUN_2d65_002d4464(gen_str_0048e260, result, gen_data_0053df40);
    }

    return 0;
  }
  result = object_ptr->u32_18;
  label_2:
  sceKernelWaitSema_00476a20(result, 1, 0);

  sceKernelSignalSema_00476a08(object_ptr->u32_18, 1);
  if (object_ptr->s32_10 != 0)
  {
    label_3:
    if (object_ptr->s8_3a != '\0')
      goto label_4;

    if ((object_ptr->s8_3c != '\0') || (object_ptr->s8_37 != '\0'))
      goto label_5;
    state = object_ptr->s8_34;
    if ((-1) < state)
      goto label_6;
    status = FUN_002e86f8(object_ptr);
    if (status == 0)
      goto label_5;
    if (object_ptr->s32_208c < 0)
    {
      status = object_ptr->s32_2088;
    }
    else
    {
      status = fn_str_pollusing_c631_002d7138(object_ptr->u32_208c);
      if (status == 0)
      {
        while (status = fn_str_pollusing_e041_002d7138(object_ptr->u32_208c), status == 0)
        {
          if (object_ptr->s8_3a != '\0')
            goto label_3;
          sceKernelDelayThread_00476988(10000);
        }

        status = object_ptr->s32_2088;
      }
      else
      {
        status = object_ptr->s32_2088;
      }
    }
    mode = object_ptr->s32_28;
    if (status < mode)
    {
      mode = status;
    }
    if (object_ptr->s8_36 == '\0')
    {
      FUN_c4f7_00375a88(GT_LOAD_P(void, object_ptr->voidptr_2084), GT_LOAD_P(void, object_ptr->voidptr_20), mode);
    }
    else
      if (object_ptr->s8_36 == '\x01')
    {
      FUN_002eae1c(object_ptr->u32_4, object_ptr->u32_20, &object_ptr->s32_2c, &frame.slot_50);
      result = object_ptr->u32_4;
      while (status = FUN_002eafd4(result, 0), status != 0)
      {
        if (object_ptr->s8_3a != '\0')
          goto label_3;
        sceKernelDelayThread_00476988(10000);
        result = object_ptr->u32_4;
      }

      if (object_ptr->s32_2c < 0)
      {
        object_ptr->u8_37 = 1;
      }
      else
      {
        if (mode < frame.slot_50)
        {
        }
        else
        {
          mode = frame.slot_50;
        }
        FUN_002eaeb8(object_ptr->u32_4, object_ptr->u32_20, object_ptr->s32_2c, object_ptr->u32_24, object_ptr->u32_2084, mode);
        result = object_ptr->u32_4;
        while (1)
        {
          status = FUN_002eafd4(result, 0);
          if (status == 0)
            goto label_7;
          if (object_ptr->s8_3a != '\0')
            break;
          sceKernelDelayThread_00476988(10000);
          result = object_ptr->u32_4;
        }

      }
      goto label_3;
    }
    label_7:
    sceKernelDcacheWritebackInvalidateAll_00476ae0();

    status = sceAtracSetData_00476b18((s32) object_ptr->s8_34, object_ptr->u32_2084, mode);
    if (status < 0)
    {
      if ((gen_data_004dbb3c & 1) == 0)
      {
        object_ptr->u8_3c = 1;
        goto label_5;
      }
      result = 0x89c;
      aux_ptr = (void *) gen_str_0048e24c;
    }
    else
    {
      status = (s32) object_ptr->s8_3e;
      if ((-1) < status)
      {
        mode = -1;
        if (status != 0)
        {
          mode = status;
        }
        status = sceAtracSetLoopNum_00476b60((s32) object_ptr->s8_34, mode);
        if (status < 0)
        {
          if ((gen_data_004dbb3c & 1) == 0)
          {
            object_ptr->u8_3c = 1;
            goto label_5;
          }
          result = 0x8a7;
          aux_ptr = (void *) gen_str_0048e2ec;
          goto label_8;
        }
      }
      state = object_ptr->s8_34;
      label_6:
      status = sceAtracGetNextSample_00476b28((s32) state, &frame.slot_4c);

      if (status < 0)
      {
        if ((gen_data_004dbb3c & 1) == 0)
        {
          object_ptr->u8_3c = 1;
          goto label_5;
        }
        result = 0x8b4;
        aux_ptr = (void *) gen_str_0048e2d0;
      }
      else
      {
        if (object_ptr->s8_3d == '\0')
        {
          frame.slot_48 = 1;
        }
        else
        {
          sceAtracGetRemainFrame_00476b68((s32) object_ptr->s8_34, &frame.slot_48);
        }
        if (frame.slot_4c < 1)
        {
          label_9:
          state = object_ptr->s8_36;

        }
        else
        {
          mode = frame.slot_4c << 2;
          status = FUN_002e8ebc(object_ptr);
          if (status < mode)
          {
            state = object_ptr->s8_36;
          }
          else
          {
            if (frame.slot_48 == 0)
              goto label_9;
            status = sceAtracDecodeData_00476b40((s32) object_ptr->s8_34, frame.slot_2080, &frame.slot_4c, &frame.slot_44, frame.slot_40);
            if (status < 0)
            {
              if ((gen_data_004dbb3c & 1) == 0)
              {
                object_ptr->u8_3c = 1;
                goto label_5;
              }
              aux_ptr = (void *) gen_str_0048e2b8;
              result = 0x8cf;
              goto label_8;
            }
            FUN_002e8ecc(object_ptr, frame.slot_2080, frame.slot_4c);
            object_ptr->u8_3d = 1;
            if (frame.slot_44 != 0)
            {
              FUN_002e8800(object_ptr);
              FUN_002eaef4(object_ptr->u32_4);
              if (object_ptr->s32_2c < 0)
              {
                object_ptr->u8_3c = 1;
              }
              else
              {
                FUN_002eae50(object_ptr->u32_4, object_ptr->u32_20, (u32) object_ptr->s32_2c);
                object_ptr->u8_3f = 0;
                object_ptr->u32_2c = 0xffffffff;
                object_ptr->u8_3c = 1;
              }
              goto label_10;
            }
            state = object_ptr->s8_36;
          }
        }
        if (state == '\x01')
        {
          if (object_ptr->s8_3f == '\0')
          {
            state = object_ptr->s8_34;
            goto label_11;
          }
          status = FUN_002eafd4(object_ptr->u32_4, 0);
          if (status != 0)
            goto label_5;
          sceKernelDcacheWritebackInvalidateAll_00476ae0();
          status = sceAtracAddStreamData_00476b58((s32) object_ptr->s8_34, object_ptr->u32_60a0);
          if ((-1) < status)
          {
            object_ptr->u8_3f = 0;
            goto label_12;
          }
          if ((gen_data_004dbb3c & 1) == 0)
          {
            object_ptr->u8_3c = 1;
            goto label_5;
          }
          result = 0x901;
        }
        else
        {
          label_12:
          state = object_ptr->s8_34;

          label_11:
          status = sceAtracGetStreamDataInfo_00476b30((s32) state, &frame.slot_3c, &frame.slot_38, &frame.slot_34);

          if (status < 0)
          {
            if ((gen_data_004dbb3c & 1) == 0)
            {
              object_ptr->u8_3c = 1;
              goto label_5;
            }
            aux_ptr = (void *) gen_str_0048e298;
            result = 0x90d;
            goto label_8;
          }
          if (frame.slot_38 < 1)
            goto label_5;
          if (object_ptr->s8_36 != '\0')
          {
            if (object_ptr->s8_36 == '\x01')
            {
              FUN_fcfe_002eaeb8(object_ptr->u32_4, object_ptr->u32_20, object_ptr->u32_2c, object_ptr->s32_24 + frame.slot_34, frame.slot_3c, frame.slot_38);
              object_ptr->u8_3f = 1;
              object_ptr->s32_60a0 = frame.slot_38;
              goto label_10;
            }
            goto label_5;
          }
          FUN_33d3_fix9e6ca9_00375a88(frame.slot_3c, (void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_20)) + frame.slot_34), frame.slot_38);
          sceKernelDcacheWritebackInvalidateAll_00476ae0();
          status = sceAtracAddStreamData_00476b58((s32) object_ptr->s8_34, frame.slot_38);
          if ((-1) < status)
            goto label_10;
          if ((gen_data_004dbb3c & 1) == 0)
          {
            object_ptr->u8_3c = 1;
            goto label_5;
          }
          result = 0x91e;
        }
        aux_ptr = (void *) gen_str_0048e27c;
      }
    }
    label_8:
    fn_str_s_s_d_s_fb06_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, result, aux_ptr, status);

    object_ptr->u8_3c = 1;
    label_5:
    sceKernelDelayThread_e041_00476988(10000);

    goto label_10;
  }
  goto label_1;
  label_4:
  FUN_73c9_002e8800(object_ptr);

  FUN_002eaef4(object_ptr->u32_4);
  if (object_ptr->s32_2c < 0)
  {
    status = object_ptr->s32_208c;
  }
  else
  {
    FUN_002eae50(object_ptr->u32_4, object_ptr->u32_20, (u32) object_ptr->s32_2c);
    object_ptr->u8_3f = 0;
    object_ptr->u32_2c = 0xffffffff;
    status = object_ptr->s32_208c;
  }
  if ((-1) < status)
  {
    FUN_af41_002d6528(status);
    object_ptr->u32_208c = 0xffffffff;
  }
  object_ptr->u8_38 = 0;
  sceKernelWaitSema_deaa_00476a20(object_ptr->u32_18, 1, 0);
  label_10:
  if (object_ptr->s32_10 == 0)
    goto label_1;

  result = object_ptr->u32_18;
  goto label_2;
}
