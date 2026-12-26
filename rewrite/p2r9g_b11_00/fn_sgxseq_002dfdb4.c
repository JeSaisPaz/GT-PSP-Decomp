/* GT PSP EBOOT 0x002dfdb4 - leaf helper */
#include "p2r9g_b11_00.h"
s32 fn_sgxseq_002dfdb4(Vtable_002dfdb4_value *value, s32 value2)
{
  u32 result;
  u32 call_result;
  s32 offset;
  u32 *aux_ptr;
  s32 *temp_ptr;
  s32 delta;
  u32 state;
  s32 distance;
  s32 stride;
  s32 amount;
  u32 out_value;
  s32 adjustment;
  s32 increment;
  u8 *steps;
  u8 *weights;
  result = GT_LOAD_FN(Vcall_002dfdb4_1, value->ptr_2c)(gt_u32_from_ptr(value), value2);
  state = result & 0xf0;
  out_value = result & 0xf;
  if (0x9f < ((s32) state))
  {
    return value2;
  }
  increment = 0;
  GT_LOAD_FN(Vcall_002dfdb4_2, value->ptr_34)(value);
  if (state == 0x20)
  {
    stride = fn_sgxseq_002dfdb4(value, 0);
    adjustment = fn_sgxseq_002dfdb4(value, 0);
    offset = fn_sgxseq_002dfdb4(value, 0);
    increment = stride;
    if (adjustment < stride)
    {
      increment = adjustment;
      adjustment = stride;
    }
    if (increment != adjustment)
    {
      if (offset < 2)
      {
        stride = FUN_002d5e2c();
        adjustment = (adjustment - increment) + 1;
        if (adjustment == 0)
        {
          GenTrap();
        }
        increment = increment + GenSrem(stride, adjustment);
      }
      else
      {
        stride = FUN_002d5e2c();
        if (offset == 0)
        {
          GenTrap();
        }
        increment = increment + (GenSrem(stride, ((adjustment - increment) / offset) + 1) * offset);
      }
    }
  }
  else
  {
    if (((s32) state) < 0x21)
    {
      if ((state == 0) || (state == 0x10))
      {
        increment = FUN_002dfd30(value, out_value);
        if (state == 0x10)
        {
          return -increment;
        }
        return increment;
      }
    }
    else
    {
      if (state == 0x40)
      {
        call_result = FUN_002dfd30(value, out_value);
        increment = FUN_002dfcd8(value, call_result);
        return increment;
      }
      if (((s32) state) < 0x41)
      {
        if (state == 0x30)
        {
          call_result = FUN_002dfd30(value, out_value);
          increment = fn_sgxsnd_002daacc(call_result);
          return increment;
        }
      }
      else
        if (state == 0x50)
      {
        increment = FUN_002dfd30(value, out_value);
        if (increment < 1)
        {
          return value2;
        }
        result = ((increment * 4) + 0xfU) & 0xfffffff0;
        steps = __builtin_alloca(result);
        weights = __builtin_alloca(result);
        temp_ptr = (void *) weights;
        aux_ptr = (void *) weights;
        adjustment = 0;
        stride = 0;
        do
        {
          distance = stride * 4;
          call_result = fn_sgxseq_002dfdb4(value, 0);
          *((u32 *) (steps + distance)) = call_result;
          offset = fn_sgxseq_002dfdb4(value, 0);
          stride = stride + 1;
          if (offset < (-offset))
          {
            offset = -offset;
          }
          *((s32 *) (weights + distance)) = offset;
          adjustment = adjustment + offset;
        }
        while (stride < increment);
        if (adjustment < 1)
        {
          adjustment = increment;
          do
          {
            adjustment = adjustment + (-1);
            *aux_ptr = 1;
            aux_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
          }
          while (adjustment != 0);
          adjustment = increment;
        }
        stride = FUN_002d5e2c();
        if (adjustment == 0)
        {
          GenTrap();
        }
        amount = 0;
        distance = 0;
        offset = *((s32 *) weights);
        do
        {
          delta = amount * 4;
          amount = amount + 1;
          temp_ptr = (s32 *) (((u8 *) temp_ptr) + 4);
          if (0 < offset)
          {
            if ((distance <= GenSrem(stride, adjustment)) && (GenSrem(stride, adjustment) < (distance + offset)))
            {
              return *((s32 *) (steps + delta));
            }
            distance = distance + offset;
          }
          if (increment <= amount)
          {
            return 0;
          }
          offset = *temp_ptr;
        }
        while (1);
      }
    }
    if ((gen_data_004dbb3c & 1) != 0)
    {
      fn_str_s_s_d_s_9c4c_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048d45c, 0x45d, gen_str_0048d520, result);
      return 0;
    }
  }
  return increment;
}
