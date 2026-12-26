/* GT PSP EBOOT 0x00365ebc - software double-precision square root for NaN/infinity/subnormal inputs */
#include "gen_bulk2_33_h.h"

u64 gen_33_h_00365ebc(u32 low_bits, u32 high_bits)
{
  s32 remainder;
  u32 high_word;
  u32 shift_count;
  u32 significand;
  u32 trial_bit;
  u32 rounded_result;
  s32 step_sum;
  u32 trial_sum;
  u32 exponent_word;
  s32 iteration_count;
  s32 exponent_adjust;
  s32 root_accumulator;
  s32 low_sign;
  s32 quotient_accumulator;
  u32 integer_root;
  u32 fraction_bits;
  u64 operation_result;

  if ((high_bits & 0x7ff00000) == 0x7ff00000)
  {
    operation_result = gen_callee_0036d394(low_bits, high_bits, low_bits, high_bits);
    operation_result = gen_callee_0036d328(low_bits, high_bits, (s32)operation_result, (s32)(((u64)operation_result) >> 0x20));
    return operation_result;
  }
  if (((s32)high_bits) < 1)
  {
    if ((low_bits == 0) && ((high_bits & 0x7fffffff) == 0))
    {
      return (((u64)high_bits) << 32) | ((u32)low_bits);
    }
    if (((s32)high_bits) < 0)
    {
      operation_result = gen_callee_0036d2b0(low_bits, high_bits, low_bits, high_bits);
      high_word = (u32)(((u64)operation_result) >> 0x20);
      operation_result = gen_callee_0036d720((s32)operation_result, high_word, (s32)operation_result, high_word);
      return operation_result;
    }
  }
  if ((((s32)high_bits) >> 0x14) == 0)
  {
    exponent_adjust = 0;
    if (high_bits == 0)
    {
      exponent_adjust = 0;
      do
      {
        high_bits = low_bits >> 0xb;
        exponent_adjust = exponent_adjust + (-0x15);
        low_bits = low_bits << 0x15;
      }
      while (high_bits == 0);
    }
    shift_count = 0;
    exponent_word = 0;
    if ((high_bits & 0x100000) == 0)
    {
      do
      {
        high_bits = high_bits << 1;
        shift_count = shift_count + 1;
      }
      while ((high_bits & 0x100000) == 0);
      exponent_word = 0x20 - shift_count;
    }
    high_bits = high_bits | (low_bits >> (exponent_word & 0x1f));
    low_bits = low_bits << (shift_count & 0x1f);
    exponent_word = (exponent_adjust - shift_count) - 0x3fe;
  }
  else
  {
    exponent_word = (((s32)high_bits) >> 0x14) - 0x3ff;
  }
  significand = (high_bits & 0xfffff) | 0x100000;
  if ((exponent_word & 1) != 0)
  {
    significand = (significand * 2) - (((s32)low_bits) >> 0x1f);
    low_bits = low_bits << 1;
  }
  remainder = (significand * 2) - (((s32)low_bits) >> 0x1f);
  low_bits = low_bits << 1;
  integer_root = 0;
  root_accumulator = 0;
  trial_bit = 0x200000;
  iteration_count = 0x16;
  do
  {
    step_sum = root_accumulator + trial_bit;
    low_sign = ((s32)low_bits) >> 0x1f;
    iteration_count = iteration_count - 1;
    low_bits = low_bits << 1;
    if (step_sum <= remainder)
    {
      remainder = remainder - step_sum;
      integer_root = integer_root + trial_bit;
      root_accumulator = step_sum + trial_bit;
    }
    remainder = (remainder * 2) - low_sign;
    trial_bit = trial_bit >> 1;
  }
  while (iteration_count != 0);
  quotient_accumulator = 0;
  fraction_bits = 0;
  trial_bit = 0x80000000;
  iteration_count = 0x20;
  do
  {
    while (1)
    {
      trial_sum = trial_bit + quotient_accumulator;
      iteration_count = iteration_count - 1;
      if ((remainder <= root_accumulator) && ((root_accumulator != remainder) || ((low_bits < trial_sum) != 0)))
      {
        break;
      }
      if (((trial_sum & 0x80000000) != 0x80000000) || ((step_sum = root_accumulator + 1, ((s32)(trial_sum + trial_bit)) < 0)))
      {
        step_sum = root_accumulator;
      }
      fraction_bits = fraction_bits + trial_bit;
      quotient_accumulator = trial_sum + trial_bit;
      remainder = (((remainder - root_accumulator) - ((u32)(low_bits < trial_sum))) * 2) - (((s32)(low_bits - trial_sum)) >> 0x1f);
      trial_bit = trial_bit >> 1;
      low_bits = (low_bits - trial_sum) * 2;
      root_accumulator = step_sum;
      if (iteration_count == 0)
      {
        goto finish_rounding;
      }
    }
    remainder = (remainder * 2) - (((s32)low_bits) >> 0x1f);
    trial_bit = trial_bit >> 1;
    low_bits = low_bits << 1;
  }
  while (iteration_count != 0);
finish_rounding:
  rounded_result = fraction_bits >> 1;
  if ((remainder != 0) || (low_bits != 0))
  {
    if (fraction_bits == 0xffffffff)
    {
      integer_root = integer_root + 1;
      rounded_result = 0;
    }
    else
    {
      rounded_result = (fraction_bits + (fraction_bits & 1)) >> 1;
    }
  }
  if ((integer_root & 1) != 0)
  {
    rounded_result = rounded_result | 0x80000000;
  }
  return (((u64)((((s32)integer_root) >> 1) + 0x3fe00000) + ((((s32)exponent_word) >> 1) * 0x100000)) << 32) | ((u32)rounded_result);
}
