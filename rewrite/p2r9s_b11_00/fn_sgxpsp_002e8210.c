/* GT PSP EBOOT 0x002e8210 - leaf helper */
#include "p2r9s_b11_00.h"
void fn_sgxpsp_002e8210(u32 value, s32 value2)
{
  u32 state;
  s32 status;
  u32 result;
  s32 mode;
  u32 offset;
  s32 delta;
  LocalView_p2r9s_b11_00_002e8210_ptr *object_ptr;
  s32 distance;
  u8 *gen_ptr_0053df80_bytes = (u8 *) GT_LOAD_P(void, gen_ptr_0053df80);
  delta = 0;
  sceKernelWaitSema_00476a20(gen_data_0053df6c, 1, 0);
  if (0 < ((s32) gen_data_0053df84))
  {
    distance = 0;
    do
    {
      object_ptr = (void *) (gen_ptr_0053df80_bytes + distance);
      offset = object_ptr->u32_38;
      if (offset != 0)
      {
        object_ptr->s8_38 = '\0';
        object_ptr->s8_39 = '\0';
        object_ptr->s8_3a = '\0';
        object_ptr->s8_3b = '\0';
        if ((offset & 0x1800) != 0)
        {
          status = object_ptr->s32_64;
          mode = object_ptr->s32_68;
          if ((status == 0) && (mode == 0))
          {
            status = 0x80ff;
            mode = 0x9fc3;
          }
          FUN_0038021c(delta, status, mode);
        }
        if ((offset & 0x3c0) != 0)
        {
          FUN_0037ff40(delta, object_ptr->u32_50, object_ptr->u32_54, object_ptr->u32_58, object_ptr->u32_5c);
        }
        if ((offset & 0x400) != 0)
        {
          FUN_0037ffa4(delta, object_ptr->u32_60);
        }
        state = offset & 0x20;
        if ((offset & 2) != 0)
        {
          status = object_ptr->s32_3c;
          if (status == 1)
          {
            if (object_ptr->s8_1 != '\0')
            {
              FUN_0037fe60(delta, 0);
              object_ptr->s8_1 = '\0';
            }
            if (object_ptr->s8_0 == '\0')
            {
              result = object_ptr->u32_48;
            }
            else
            {
              FUN_0037fe24(delta);
              result = object_ptr->u32_48;
            }
            FUN_003800ac(delta, result);
            status = FUN_0037fde8(delta);
            if (status < 0)
            {
              FUN_0037fe24(delta);
              FUN_0037fde8(delta);
              object_ptr->s8_0 = '\x01';
            }
            else
            {
              object_ptr->s8_0 = '\x01';
            }
          }
          else
            if (status < 2)
          {
            state = offset & 0x20;
            if (status != 0)
              goto label_1;
            if (object_ptr->s8_1 != '\0')
            {
              FUN_0037fe60(delta, 0);
              object_ptr->s8_1 = '\0';
            }
            if (object_ptr->s8_0 == '\0')
            {
              result = object_ptr->u32_40;
            }
            else
            {
              FUN_0037fe24(delta);
              result = object_ptr->u32_40;
            }
            FUN_0037fff4(delta, result, object_ptr->u32_44, 1);
            status = FUN_0037fde8(delta);
            if (status < 0)
            {
              FUN_0037fe24(delta);
              FUN_0037fde8(delta);
              object_ptr->s8_0 = '\x01';
            }
            else
            {
              object_ptr->s8_0 = '\x01';
            }
          }
          else
          {
            if (status == 2)
            {
              if (object_ptr->s8_1 == '\0')
              {
                FUN_0037fe24(delta);
                state = 0;
                goto label_1;
              }
              label_2:
              FUN_0037ff40(delta, 0, 0, 0, 0);

              FUN_0037fe60(delta, 0);
              object_ptr->s8_1 = '\0';
            }
            else
            {
              if (status != 3)
                goto label_3;
              if (object_ptr->s8_1 != '\0')
                goto label_2;
              FUN_0038021c(delta, 0x80ff, 0x9fe6);
            }
            offset = 0;
            FUN_0037fe24(delta);
            object_ptr->s8_0 = '\0';
          }
          label_3:
          state = offset & 0x20;

        }
        label_1:
        if ((state != 0) && ((status = object_ptr->s32_4c, object_ptr->s8_1 != status)))
        {
          FUN_0037fe60(delta, status);
          object_ptr->s8_1 = (s8) status;
        }

      }
      delta = delta + 1;
      distance = distance + 0x6c;
    }
    while (((s32) (__INTPTR_TYPE__) delta) < ((s32) (__INTPTR_TYPE__) gen_data_0053df84));
  }
  gen_data_0053df90 = gen_data_0053df8c;
  gen_data_0053df8c = gen_data_0053df8c + 1;
  sceKernelSignalSema_00476a08(gen_data_0053df6c, 1);
  if (value2 == 0)
  {
    delta = FUN_0037fc84(value, 0x1000, 0x1000);
    if (((-1) < delta) || ((gen_data_004dbb3c & 1) == 0))
      goto label_4;
    object_ptr = (void *) gen_str_0048e0f0;
    result = 0x66b;
  }
  else
  {
    delta = FUN_0037fc2c(value);
    if (((-1) < delta) || ((gen_data_004dbb3c & 1) == 0))
      goto label_4;
    object_ptr = (void *) gen_str_0048e0dc;
    result = 0x664;
  }
  fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, result, object_ptr, delta);
  label_4:
  delta = FUN_00380270();

  offset = 0;
  if (0 < ((s32) gen_data_0053df84))
  {
    distance = 0;
    do
    {
      state = offset & 0x1f;
      offset = offset + 1;
      if (((delta >> state) & 1U) != 0)
      {
        *(gen_ptr_0053df80_bytes + distance) = 0;
      }
      distance = distance + 0x6c;
    }
    while (((s32) (__INTPTR_TYPE__) ((u32) ((s32) offset))) < ((s32) (__INTPTR_TYPE__) gen_data_0053df84));
  }
  return;
}
