/* GT PSP EBOOT 0x002e1d60 - leaf helper */
#include "p2r9g_b11_00.h"
u32 fn_sgxseq_002e1d60(u32 value, Arg1Object_ebe88f *value2, s32 value3)
{
  u8 result;
  u32 call_result;
  FnPtr_002e1d60_ptr word;
  s32 state;
  u32 out_value;
  u32 status_value;
  u32 status;
  u32 op_result;
  u32 mode;
  op_result = value2->u32_48;
  call_result = GT_LOAD_FN(Vcall_002e1d60_2, value2->ptr_2c)(value2, gt_u32_from_ptr(value2), value3);
  if ((call_result & 0x80) == 0)
  {
    result = value2->u8_54;
  }
  else
  {
    result = GT_LOAD_FN(Vcall_002e1d60_1, value2->ptr_34)(value2);
    value2->u8_54 = result;
  }
  status_value = (u32) result;
  mode = status_value & 0xf0;
  status = status_value & 0xf;
  if ((((((s32) (value2->u8_84)) <= ((s32) mode)) && (((s32) mode) <= ((s32) (value2->u8_85)))) && (((s32) (value2->u8_86)) <= ((s32) status))) && (((s32) status) <= ((s32) (value2->u8_87))))
  {
    state = GT_LOAD_FN(Vcall_002e1d60_3, value2->ptr_30)(value2, 1);
    out_value = GT_LOAD_FN(Vcall_002e1d60_3, value2->ptr_30)(value2, 0);
    FUN_002dccd8(GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002e1d60_2, GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002e1d60_1, value2->ptr_10)->ptr_10)->u32_8, ((status_value << 0x10) | (state << 8)) | out_value);
  }
  if (mode == 0xb0)
  {
    state = FUN_002e1878(value2, status);
    if (state == 0)
    {
      value2->u32_48 = op_result;
      value2->u32_4c = 0;
      return 0;
    }
    return 1;
  }
  if (((s32) mode) < 0xb1)
  {
    if (mode == 0x90)
    {
      op_result = 1;
      label_1:
      FUN_002e177c(value, value2, status, op_result);

      return 1;
    }
    if (((s32) mode) < 0x91)
    {
      if (mode == 0x80)
      {
        op_result = 0;
        goto label_1;
      }
    }
    else
      if (mode == 0xa0)
    {
      FUN_002e1ba8(value2, status);
      return 1;
    }
  }
  else
  {
    if (mode == 0xd0)
    {
      FUN_002e1bdc(value2, status);
      return 1;
    }
    if (((s32) mode) < 0xd1)
    {
      if (mode == 0xc0)
      {
        FUN_002e1b50(value2, status);
        return 1;
      }
    }
    else
    {
      if (mode == 0xe0)
      {
        FUN_002e1bfc(value2, status);
        return 1;
      }
      if (mode == 0xf0)
      {
        FUN_002e1c60(value2, status);
        return 1;
      }
    }
  }
  if ((gen_data_004dbb3c & 1) != 0)
  {
    fn_str_s_s_d_s_9c4c_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048d45c, 0x9aa, gen_str_0048d8ec, status_value);
  }
  if (value3 == 0)
  {
    word = (FnPtr_002e1d60_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_002e1d60_1, value2->ptr_34));
  }
  else
  {
    value2->u8_55 = 1;
    word = (FnPtr_002e1d60_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_002e1d60_1, value2->ptr_34));
  }
  (*word)(value2);
  return 1;
}
