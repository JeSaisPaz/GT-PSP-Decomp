/* GT PSP EBOOT 0x0032c284 - leaf helper */
#include "p2_b12_00.h"
u32 gen_p2_b12_00_0032c284(Arg0Object_ce603c *value, Arg1Object_ff3281 *object2)
{
  Frame_0032c284 frame;
  u8 state;
  s32 status;
  u8 *aux_ptr;
  void *temp_ptr;
  u32 result;
  u32 mode;
  s32 word;
  u32 call_result;
  s32 offset;
  s32 flag;
  u64 out_value;
  FUN_003304e0(((void *) value) + 0x8fc);
  if (value->s32_c < 0)
  {
    state = value->u8_4;
  }
  else
  {
    FUN_0032c1c4(value);
    if ((-1) < value->s32_c)
    {
      call_result = 0;
      goto label_1;
    }
    state = value->u8_4;
  }
  if ((state == '\0') && ((status = FUN_0032c000(value, object2->s32_24 + object2->s32_10), status == 0)))
  {
    call_result = 0;
  }
  else
  {
    FUN_0032b44c(value);
    status = object2->s32_0;
    if (status == 1)
    {
      aux_ptr = gen_code_0032d5f4;
      call_result = 1;
      value->u8_5 = 1;
    }
    else
      if (status == 2)
    {
      value->u8_5 = 1;
      aux_ptr = gen_code_0032cda0;
      call_result = 3;
    }
    else
    {
      if (status != 0)
      {
        call_result = 0;
        goto label_1;
      }
      aux_ptr = gen_code_0032cf78;
      call_result = 2;
      value->u8_5 = 0;
    }
    status = sceNetAdhocMatchingCreate_00476ea8(call_result, object2->s32_4, (u16) object2->u16_c, object2->s32_10, object2->s32_14, object2->s32_18, object2->s32_1c, object2->s32_20, aux_ptr);
    if (status < 0)
    {
      call_result = 0;
    }
    else
    {
      offset = object2->s32_2c;
      flag = object2->s32_34;
      if (offset < 0xc00)
      {
        offset = offset + 0xc00;
      }
      if (flag == 0)
      {
        flag = 0xc00;
      }
      out_value = sceKernelGetSystemTimeWide_0032a05c();
      word = object2->s32_44;
      value->s32_c = status;
      mode = ((u32) out_value) + (word * 1000);
      value->u32_12b0 = mode;
      value->u32_12b4 = (((u32) (mode < ((u32) out_value))) + ((s32) (((u64) out_value) >> 0x20))) + ((word * 1000) >> 0x1f);
      call_result = FUN_0032a0b0();
      temp_ptr = FUN_00331214();
      FUN_003304e0(temp_ptr);
      frame.slot_40[0] = 0;
      SysMemUserForUser_0xdb83a952_00476950(value->u32_964c, frame.slot_40);
      FUN_0032b1b4(&value->u32_964c);
      status = sceNetAdhocMatchingStart_00476e98(value->u32_c, object2->s32_28, offset, object2->s32_30, flag, object2->s32_38, gt_ptr_from_u32(object2->s32_3c));
      if (status < 0)
      {
        result = fn_str_pdi_radm_0032b17c(0x4c00, 0);
        value->u32_964c = result;
      }
      else
      {
        FUN_00331220(frame.slot_40[0], 0x4c00);
      }
      FUN_0033057c(temp_ptr);
      FUN_0032a0a4(call_result);
      if ((-1) < status)
      {
        if (object2->s32_0 == 1)
        {
          call_result = value->u32_a0;
          temp_ptr = GT_LOAD_P(void, value->voidptr_a4);
          value->u32_12a8 = 0;
          value->u32_928 = call_result;
          GT_STORE_P(value->ptr_92c , temp_ptr);
          value->u32_930 = 0;
        }
        else
        {
          value->u32_12a8 = 0xffffffff;
        }
        status = FUN_0032b550(value, object2->s32_8);
        if (status != 0)
        {
          value->s8_7 = (s8) object2->u8_40;
          value->s32_10 = object2->s32_4;
          call_result = 1;
          if (object2->s32_0 == 1)
          {
            FUN_0032b690(value);
          }
          goto label_1;
        }
      }
      FUN_0032c110(value);
      call_result = 0;
    }
  }
  label_1:
  FUN_73c9_0033057c(((void *) value) + 0x8fc);

  return call_result;
}
