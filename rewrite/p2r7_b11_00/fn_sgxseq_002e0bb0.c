/* GT PSP EBOOT 0x002e0bb0 - leaf helper */
#include "p2r7_b11_00.h"
#include "../include/gt_div.h"
u32 fn_sgxseq_002e0bb0(u32 value, Arg1Object_4cc467 *value2, s32 value3)
{
  u32 result;
  s32 state;
  u32 call_result;
  u32 out_value;
  u32 status_value;
  u32 op_result;
  u32 computed;
  u32 response;
  u32 outcome;
  u32 return_value;
  u32 status;
  u32 offset;
  u32 delta;
  s32 mode;
  u32 sum_value;
  u32 evaluation;
  u32 value_result;
  value_result = value2->u32_48;
  while (result = GT_LOAD_FN(Vcall_002e0bb0_1, value2->ptr_34)(value2), (result & 0xf0) < 0xa0)
  {
    state = GT_LOAD_FN(Vcall_002e0bb0_2, value2->ptr_38)(value2);
    if (state < 1)
    {
      return 0;
    }
  }

  switch (result)
  {
    case 0xb0:
      value_result = fn_sgxseq_900b_002dfdb4(value2, 0);
      sum_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      evaluation = fn_sgxseq_900b_002dfdb4(value2, 0);
      computed = fn_sgxseq_900b_002dfdb4(value2, 0);
      FUN_002e0a90(value, value2, value_result, sum_value, evaluation, computed);
      return 1;

    case 0xb1:
      value_result = fn_sgxseq_900b_002dfdb4(value2, 0);
      sum_value = 0;
      goto label_1;

    case 0xb2:
      value_result = fn_sgxseq_900b_002dfdb4(value2, 0);
      sum_value = 1;
      label_1:
    FUN_002e0afc(value, value2, value_result, sum_value);

      return 1;

    case 0xb3:
      sum_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      state = FUN_002e0b68(value, value2, sum_value);
      goto label_2;

    case 0xb4:

    case 0xb5:

    case 0xb6:

    case 0xb7:

    case 0xb8:

    case 0xb9:

    case 0xba:

    case 0xbb:

    case 0xbc:

    case 0xbd:

    case 0xbe:

    case 0xbf:

    case 0xc4:

    case 0xc5:

    case 0xc6:

    case 199:

    case 200:

    case 0xc9:

    case 0xca:

    case 0xcb:

    case 0xcc:

    case 0xcd:

    case 0xce:

    case 0xcf:

    case 0xd6:

    case 0xd7:

    case 0xd8:

    case 0xd9:

    case 0xda:

    case 0xdb:

    case 0xdc:

    case 0xdd:

    case 0xde:

    case 0xdf:

    case 0xe9:

    case 0xea:

    case 0xeb:

    case 0xec:

    case 0xed:

    case 0xee:

    case 0xef:

    case 0xfc:

    case 0xfd:

    default:
      if ((gen_data_004dbb3c & 1) != 0)
    {
      fn_str_s_s_d_s_9c4c_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048d45c, 0x7ff, gen_str_0048d550, result);
    }
      if (value3 == 0)
    {
      return 1;
    }

    case 0xff:
      value2->u8_55 = 1;
      return 1;

    case 0xc0:
      value_result = fn_sgxseq_900b_002dfdb4(value2, 0);
      sum_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      evaluation = fn_sgxseq_900b_002dfdb4(value2, 0);
      computed = fn_sgxseq_900b_002dfdb4(value2, 0);
      response = fn_sgxseq_900b_002dfdb4(value2, 0);
      outcome = fn_sgxseq_900b_002dfdb4(value2, 0);
      FUN_002e0688(value2, value_result, sum_value, evaluation, computed, response, outcome);
      return 1;

    case 0xc1:
      value_result = fn_sgxseq_900b_002dfdb4(value2, 0);
      sum_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      evaluation = fn_sgxseq_900b_002dfdb4(value2, 0);
      FUN_002e0778(value2, value_result, sum_value, evaluation);
      return 1;

    case 0xc2:
      value_result = fn_sgxseq_900b_002dfdb4(value2, 0);
      sum_value = fn_sgxseq_900b_002dfdb4(value2, 0xc);
      evaluation = fn_sgxseq_900b_002dfdb4(value2, 0xc);
      computed = fn_sgxseq_900b_002dfdb4(value2, 0);
      FUN_002e07c4(value2, value_result, sum_value, evaluation, computed);
      return 1;

    case 0xc3:
      value_result = fn_sgxseq_900b_002dfdb4(value2, 0);
      sum_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      evaluation = fn_sgxseq_900b_002dfdb4(value2, 0);
      computed = fn_sgxseq_900b_002dfdb4(value2, 0);
      response = fn_sgxseq_900b_002dfdb4(value2, 0);
      outcome = fn_sgxseq_900b_002dfdb4(value2, 0);
      return_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      call_result = fn_sgxseq_900b_002dfdb4(value2, 0);
      out_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      status_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      op_result = fn_sgxseq_900b_002dfdb4(value2, 0);
      FUN_002e093c(value2, value_result, sum_value, evaluation, computed, response, outcome, return_value, call_result, out_value, status_value, op_result);
      return 1;

    case 0xd0:
      value_result = fn_sgxseq_900b_002dfdb4(value2, 0);
      sum_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      evaluation = fn_sgxseq_900b_002dfdb4(value2, 0);
      computed = fn_sgxseq_900b_002dfdb4(value2, 0x1000);
      FUN_002e0488(value2, value_result, sum_value, evaluation, computed);
      return 1;

    case 0xd1:
      value_result = fn_sgxseq_900b_002dfdb4(value2, 0);
      sum_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      evaluation = 0;
      goto label_3;

    case 0xd2:
      value_result = fn_sgxseq_900b_002dfdb4(value2, 0);
      sum_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      evaluation = 1;
      label_3:
    FUN_002e0634(value2, value_result, evaluation, sum_value);

      return 1;

    case 0xd3:
      sum_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      state = fn_sgxseq_900b_002dfdb4(value2, 0);
      if ((state == 0) && ((result = FUN_002e4684((s32) value2->s16_1a, sum_value), (result & 1) != 0)))
      goto label_4;
      if (state != 1)
    {
      return 1;
    }
      state = FUN_002e0994(value2, sum_value);
      label_2:
    if (state == 0)
    {
      return 1;
    }

      label_4:
    value2->u32_48 = value_result;

      value2->u32_4c = 0;
      return 0;

    case 0xd4:
      value_result = fn_sgxseq_900b_002dfdb4(value2, 0);
      sum_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      evaluation = fn_sgxseq_900b_002dfdb4(value2, 0x1000);
      computed = fn_sgxseq_900b_002dfdb4(value2, 0x80);
      response = fn_sgxseq_900b_002dfdb4(value2, 0);
      outcome = fn_sgxseq_900b_002dfdb4(value2, 0);
      return_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      FUN_002e04c8(value2, value_result, sum_value, evaluation, computed, response, outcome, return_value);
      return 1;

    case 0xd5:
      value_result = fn_sgxseq_900b_002dfdb4(value2, 0);
      sum_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      evaluation = fn_sgxseq_900b_002dfdb4(value2, 0x1000);
      computed = fn_sgxseq_900b_002dfdb4(value2, 0x80);
      response = fn_sgxseq_900b_002dfdb4(value2, 0);
      outcome = fn_sgxseq_900b_002dfdb4(value2, 0);
      return_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      FUN_002e0518(value2, value_result, sum_value, evaluation, computed, response, outcome, return_value);
      return 1;

    case 0xe0:

    case 0xe1:

    case 0xe2:

    case 0xe3:

    case 0xe4:

    case 0xe5:

    case 0xe6:

    case 0xe7:

    case 0xe8:
      status = GT_LOAD_FN(Vcall_002e0bb0_1, value2->ptr_34)(value2);
      value_result = FUN_002dfd30(value2, status & 0xf);
      offset = fn_sgxseq_900b_002dfdb4(value2, 0);
      status = status & 0xf0;
      delta = fn_sgxseq_900b_002dfdb4(value2, 0);
      if ((status != 0x30) && (status != 0x40))
    {
      return 1;
    }
      switch (result)
    {
      case 0xe0:
        break;

      case 0xe1:
        offset = offset + delta;
        break;

      case 0xe2:
        offset = offset - delta;
        break;

      case 0xe3:
        offset = offset * delta;
        goto label_5;

      case 0xe4:
        state = FUN_002e0ba4(delta, 1);
        offset = gt_sdiv((s32) offset, state);
        goto label_6;

      case 0xe5:
        state = FUN_002e0ba4(delta, 1);
        offset = GenSrem((s32) offset, state);
        label_6:
      if (state == 0)
      {
        GenTrap();
      }

        goto label_5;

      case 0xe6:
        offset = offset & delta;
        break;

      case 0xe7:
        offset = offset | delta;
        break;

      case 0xe8:
        offset = offset ^ delta;
        break;

      default:
        goto label_5;

    }

      label_5:
    if (status == 0x30)
    {
      fn_sgxsnd_002daa5c(value_result, offset);
      return 1;
    }

      if (status == 0x40)
    {
      FUN_002dfc84(value2, value_result, offset);
      return 1;
    }
      return 1;

    case 0xf0:
      return 1;

    case 0xf1:
      value_result = fn_sgxseq_900b_002dfdb4(value2, 0);
      FUN_002e0144(value2, value_result);
      return 1;

    case 0xf2:
      sum_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      break;

    case 0xf3:
      value_result = fn_sgxseq_900b_002dfdb4(value2, 0);
      fn_sgxseq_002df678(value2, value_result);
      return 1;

    case 0xf4:
      state = fn_sgxseq_002df708(value2);
      if (state != 0)
    {
      return 1;
    }
      goto label_4;

    case 0xf5:
      state = fn_sgxseq_900b_002dfdb4(value2, 0);
      mode = fn_sgxseq_900b_002dfdb4(value2, 0);
      sum_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      if (state != mode)
    {
      return 1;
    }
      break;

    case 0xf6:
      state = fn_sgxseq_900b_002dfdb4(value2, 0);
      mode = fn_sgxseq_900b_002dfdb4(value2, 0);
      sum_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      if (state == mode)
    {
      return 1;
    }
      break;

    case 0xf7:
      state = fn_sgxseq_900b_002dfdb4(value2, 0);
      mode = fn_sgxseq_900b_002dfdb4(value2, 0);
      sum_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      if (mode <= state)
    {
      return 1;
    }
      break;

    case 0xf8:
      state = fn_sgxseq_900b_002dfdb4(value2, 0);
      mode = fn_sgxseq_900b_002dfdb4(value2, 0);
      sum_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      if (mode < state)
    {
      return 1;
    }
      break;

    case 0xf9:
      value_result = fn_sgxseq_900b_002dfdb4(value2, 0);
      FUN_002dccd8(GT_LOAD_P(LocalView_p2r7_b11_00_NestedView_002e0bb0_2, GT_LOAD_P(LocalView_p2r7_b11_00_NestedView_002e0bb0_1, value2->ptr_10)->ptr_10)->u32_8, value_result);
      return 1;

    case 0xfa:
      value_result = fn_sgxseq_900b_002dfdb4(value2, 0);
      sum_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      FUN_002e0230(value2, value_result, sum_value);
      return 1;

    case 0xfb:
      value_result = fn_sgxseq_900b_002dfdb4(value2, 0);
      sum_value = fn_sgxseq_900b_002dfdb4(value2, 0);
      evaluation = fn_sgxseq_900b_002dfdb4(value2, 0);
      FUN_002e030c(value2, value_result, sum_value, evaluation);
      return 1;

    case 0xfe:
      value_result = fn_sgxseq_900b_002dfdb4(value2, 0);
      if ((gen_data_004dbb3c & 4) == 0)
    {
      return 1;
    }
      FUN_592c_002d4464(gen_str_0048d56c, value_result, value_result);
      return 1;

  }

  state = fn_sgxseq_002e017c(value2, sum_value, value_result);
  if (state == 0)
  {
    return 1;
  }
  return 0;
}
