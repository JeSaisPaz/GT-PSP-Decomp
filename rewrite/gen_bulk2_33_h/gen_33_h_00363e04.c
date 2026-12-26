/* GT PSP EBOOT 0x00363e04 - software double-precision trigonometric range reduction and polynomial evaluation */
#include "gen_bulk2_33_h.h"

static __inline__ u32 lo32(u64 bits)
{
  union { u64 whole; struct { u32 lo; u32 hi; } part; } v;
  v.whole = bits;
  return v.part.lo;
}

static __inline__ u32 hi32(u64 bits)
{
  union { u64 whole; struct { u32 lo; u32 hi; } part; } v;
  v.whole = bits;
  return v.part.hi;
}

static __inline__ u64 pack64(u32 lo, u32 hi)
{
  union { u64 whole; struct { u32 lo; u32 hi; } part; } v;
  v.part.lo = lo;
  v.part.hi = hi;
  return v.whole;
}

u64 gen_33_h_00363e04(s32 input_low, u32 input_high)
{
  u32 absolute_high;
  s32 compare_status;
  u32 reduced_low;
  u32 reduced_high;
  u32 square_high;
  u32 root_high;
  u32 operand_low;
  u32 operand_high;
  u64 output_bits;
  u64 accum_a;
  u64 accum_b;
  u64 sqrt_result;

  output_bits = pack64(input_low, input_high);
  absolute_high = input_high & 0x7fffffff;
  if (((s32) absolute_high) < 0x3ff00000)
  {
    if (((s32) absolute_high) < 0x3fe00000)
    {
      if (0x3e3fffff < ((s32) absolute_high))
      {
        accum_a = gen_callee_0036d394(input_low, input_high, input_low, input_high);
        operand_high = hi32(accum_a);
        operand_low = lo32(accum_a);
        accum_a = gen_callee_0036d394(operand_low, operand_high, gen_data_004b2660, gen_data_004b2664);
        accum_a = gen_callee_0036d328(lo32(accum_a), hi32(accum_a), gen_data_004b2668, gen_data_004b266c);
        accum_a = gen_callee_0036d394(operand_low, operand_high, lo32(accum_a), hi32(accum_a));
        accum_a = gen_callee_0036d2b0(lo32(accum_a), hi32(accum_a), gen_data_004b2670, gen_data_004b2674);
        accum_a = gen_callee_0036d394(operand_low, operand_high, lo32(accum_a), hi32(accum_a));
        accum_a = gen_callee_0036d328(lo32(accum_a), hi32(accum_a), gen_data_004b2678, gen_data_004b267c);
        accum_a = gen_callee_0036d394(operand_low, operand_high, lo32(accum_a), hi32(accum_a));
        accum_a = gen_callee_0036d2b0(lo32(accum_a), hi32(accum_a), gen_data_004b2680, gen_data_004b2684);
        accum_a = gen_callee_0036d394(operand_low, operand_high, lo32(accum_a), hi32(accum_a));
        accum_a = gen_callee_0036d328(lo32(accum_a), hi32(accum_a), gen_data_004b2688, gen_data_004b268c);
        accum_a = gen_callee_0036d394(operand_low, operand_high, lo32(accum_a), hi32(accum_a));
        accum_b = gen_callee_0036d394(operand_low, operand_high, gen_data_004b2690, gen_data_004b2694);
        accum_b = gen_callee_0036d2b0(lo32(accum_b), hi32(accum_b), gen_data_004b2698, gen_data_004b269c);
        accum_b = gen_callee_0036d394(operand_low, operand_high, lo32(accum_b), hi32(accum_b));
        accum_b = gen_callee_0036d328(lo32(accum_b), hi32(accum_b), gen_data_004b26a0, gen_data_004b26a4);
        accum_b = gen_callee_0036d394(operand_low, operand_high, lo32(accum_b), hi32(accum_b));
        accum_b = gen_callee_0036d2b0(lo32(accum_b), hi32(accum_b), gen_data_004b26a8, gen_data_004b26ac);
        accum_b = gen_callee_0036d394(operand_low, operand_high, lo32(accum_b), hi32(accum_b));
        accum_b = gen_callee_0036d328(lo32(accum_b), hi32(accum_b), gen_data_004b2658, gen_data_004b265c);
        accum_a = gen_callee_0036d720(lo32(accum_a), hi32(accum_a), lo32(accum_b), hi32(accum_b));
        accum_a = gen_callee_0036d394(input_low, input_high, lo32(accum_a), hi32(accum_a));
        goto finish_combine;
      }
      accum_a = gen_callee_0036d328(input_low, input_high, gen_data_004b2650, gen_data_004b2654);
      compare_status = (s32)gen_callee_0036da90(lo32(accum_a), hi32(accum_a), gen_data_004b2658, gen_data_004b265c);
      if (0 < compare_status)
      {
        return output_bits;
      }
    }
    accum_a = gen_callee_0036a268(input_low, input_high);
    operand_high = gen_data_004b265c;
    operand_low = gen_data_004b2658;
    accum_a = gen_callee_0036d2b0(gen_data_004b2658, gen_data_004b265c, lo32(accum_a), hi32(accum_a));
    accum_a = gen_callee_0036d394(lo32(accum_a), hi32(accum_a), gen_data_004b26b0, gen_data_004b26b4);
    reduced_high = hi32(accum_a);
    reduced_low = lo32(accum_a);
    accum_a = gen_callee_0036d394(reduced_low, reduced_high, gen_data_004b2660, gen_data_004b2664);
    accum_a = gen_callee_0036d328(lo32(accum_a), hi32(accum_a), gen_data_004b2668, gen_data_004b266c);
    accum_a = gen_callee_0036d394(reduced_low, reduced_high, lo32(accum_a), hi32(accum_a));
    accum_a = gen_callee_0036d2b0(lo32(accum_a), hi32(accum_a), gen_data_004b2670, gen_data_004b2674);
    accum_a = gen_callee_0036d394(reduced_low, reduced_high, lo32(accum_a), hi32(accum_a));
    accum_a = gen_callee_0036d328(lo32(accum_a), hi32(accum_a), gen_data_004b2678, gen_data_004b267c);
    accum_a = gen_callee_0036d394(reduced_low, reduced_high, lo32(accum_a), hi32(accum_a));
    accum_a = gen_callee_0036d2b0(lo32(accum_a), hi32(accum_a), gen_data_004b2680, gen_data_004b2684);
    accum_a = gen_callee_0036d394(reduced_low, reduced_high, lo32(accum_a), hi32(accum_a));
    accum_a = gen_callee_0036d328(lo32(accum_a), hi32(accum_a), gen_data_004b2688, gen_data_004b268c);
    accum_a = gen_callee_0036d394(reduced_low, reduced_high, lo32(accum_a), hi32(accum_a));
    square_high = hi32(accum_a);
    accum_b = gen_callee_0036d394(reduced_low, reduced_high, gen_data_004b2690, gen_data_004b2694);
    accum_b = gen_callee_0036d2b0(lo32(accum_b), hi32(accum_b), gen_data_004b2698, gen_data_004b269c);
    accum_b = gen_callee_0036d394(reduced_low, reduced_high, lo32(accum_b), hi32(accum_b));
    accum_b = gen_callee_0036d328(lo32(accum_b), hi32(accum_b), gen_data_004b26a0, gen_data_004b26a4);
    accum_b = gen_callee_0036d394(reduced_low, reduced_high, lo32(accum_b), hi32(accum_b));
    accum_b = gen_callee_0036d2b0(lo32(accum_b), hi32(accum_b), gen_data_004b26a8, gen_data_004b26ac);
    accum_b = gen_callee_0036d394(reduced_low, reduced_high, lo32(accum_b), hi32(accum_b));
    accum_b = gen_callee_0036d328(lo32(accum_b), hi32(accum_b), operand_low, operand_high);
    operand_high = hi32(accum_b);
    sqrt_result = gen_callee_00365ebc(reduced_low, reduced_high);
    root_high = hi32(sqrt_result);
    operand_low = lo32(sqrt_result);
    if (((s32) absolute_high) < 0x3fef3333)
    {
      accum_a = gen_callee_0036d720(lo32(accum_a), square_high, lo32(accum_b), operand_high);
      accum_b = gen_callee_0036d328(operand_low, root_high, operand_low, root_high);
      accum_a = gen_callee_0036d394(lo32(accum_a), hi32(accum_a), lo32(accum_b), hi32(accum_b));
      accum_b = gen_callee_0036d394(0, root_high, 0, root_high);
      accum_b = gen_callee_0036d2b0(reduced_low, reduced_high, lo32(accum_b), hi32(accum_b));
      sqrt_result = gen_callee_0036d328(operand_low, root_high, 0, root_high);
      accum_b = gen_callee_0036d720(lo32(accum_b), hi32(accum_b), lo32(sqrt_result), hi32(sqrt_result));
      operand_high = gen_data_004b26bc;
      operand_low = gen_data_004b26b8;
      accum_b = gen_callee_0036d394(lo32(accum_b), hi32(accum_b), gen_data_004b26b8, gen_data_004b26bc);
      accum_b = gen_callee_0036d328(lo32(accum_b), hi32(accum_b), gen_data_004b2648, gen_data_004b264c);
      accum_a = gen_callee_0036d2b0(lo32(accum_a), hi32(accum_a), lo32(accum_b), hi32(accum_b));
      accum_b = gen_callee_0036d394(0, root_high, operand_low, operand_high);
      operand_high = gen_data_004b26c4;
      operand_low = gen_data_004b26c0;
      accum_b = gen_callee_0036d328(lo32(accum_b), hi32(accum_b), gen_data_004b26c0, gen_data_004b26c4);
      accum_a = gen_callee_0036d2b0(lo32(accum_a), hi32(accum_a), lo32(accum_b), hi32(accum_b));
    }
    else
    {
      accum_a = gen_callee_0036d720(lo32(accum_a), square_high, lo32(accum_b), operand_high);
      accum_a = gen_callee_0036d394(operand_low, root_high, lo32(accum_a), hi32(accum_a));
      accum_a = gen_callee_0036d328(operand_low, root_high, lo32(accum_a), hi32(accum_a));
      operand_low = hi32(accum_a);
      accum_a = gen_callee_0036d328(lo32(accum_a), operand_low, lo32(accum_a), operand_low);
      accum_a = gen_callee_0036d2b0(lo32(accum_a), hi32(accum_a), gen_data_004b2648, gen_data_004b264c);
      operand_low = gen_data_004b2640;
      operand_high = gen_data_004b2644;
    }
    output_bits = gen_callee_0036d2b0(operand_low, operand_high, lo32(accum_a), hi32(accum_a));
    if ((input_high == 0) || ((input_high & 0x80000000U) != 0))
    {
      output_bits = output_bits ^ 0x8000000000000000;
    }
  }
  else
  {
    if ((absolute_high != 0x3ff00000) || (input_low != 0))
    {
      accum_a = gen_callee_0036d2b0(input_low, input_high, input_low, input_high);
      operand_low = hi32(accum_a);
      output_bits = gen_callee_0036d720(lo32(accum_a), operand_low, lo32(accum_a), operand_low);
      return output_bits;
    }
    output_bits = gen_callee_0036d394(input_low, input_high, gen_data_004b2640, gen_data_004b2644);
    accum_a = gen_callee_0036d394(input_low, input_high, gen_data_004b2648, gen_data_004b264c);
  finish_combine:
    output_bits = gen_callee_0036d328((s32)output_bits, hi32(output_bits), lo32(accum_a), hi32(accum_a));
  }
  return output_bits;
}
