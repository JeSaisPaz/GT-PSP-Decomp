/* GT PSP EBOOT 0x00378abc - newlib _strtod_r (David Gay's algorithm). Doubles are kept as their bits: the
 * arithmetic goes through the EBOOT's soft-double routines. */
#include "p2r9g_b13_01.h"

#define HI(x) ((u32) ((u64) (x) >> 0x20))
#define LO(x) ((u32) (x))
#define BITS(hi, lo) (((u64) (u32) (hi) << 0x20) | (u32) (lo))
#define ADD(a, b) ((u64) FUN_0036d328(LO(a), HI(a), LO(b), HI(b)))
#define SUB(a, b) ((u64) FUN_0036d2b0(LO(a), HI(a), LO(b), HI(b)))
#define MUL(a, b) ((u64) FUN_0036d394(LO(a), HI(a), LO(b), HI(b)))
#define DIV(a, b) ((u64) FUN_0036d720(LO(a), HI(a), LO(b), HI(b)))
#define ULP(a) ((u64) FUN_0037dd1c(LO(a), HI(a)))
#define FROM_INT(i) ((u64) FUN_0036dce0((u32) (i)))
#define TO_INT(a) ((s32) (__INTPTR_TYPE__) FUN_0036ddc8(LO(a), HI(a)))
#define PTR(a) ((void *) (__UINTPTR_TYPE__) (u32) (a))
#define NEGATE(a) ((a) ^ 0x8000000000000000ULL)
#define TABLE(base, i) (*(const u64 *) (const void *) ((const u8 *) (base) + (i) * 8))
#define TENS(i) TABLE(gen_arru32_00493640, i)
#define TINY_TENS(i) TABLE(gen_arru32_004935f0, i)
#define BIG_TENS(i) TABLE(gen_arru32_00493618, i)

#define D_HALF 0x3fe0000000000000ULL
#define D_ONE 0x3ff0000000000000ULL
#define D_TWO 0x4000000000000000ULL
#define D_TWO_32 0x41f0000000000000ULL
#define D_HUGE 0x7ff0000000000000ULL
#define D_MAX 0x7fefffffffffffffULL
#define D_JUST_BELOW_HALF 0x3fdfffff94a03595ULL
#define D_JUST_ABOVE_HALF 0x3fe0000035afe535ULL
#define D_JUST_BELOW_QUARTER 0x3fcfffff94a03595ULL

#define EXP_MASK 0x7ff00000u
#define EXP_ONE 0x00100000u
#define FRAC_MASK 0x000fffffu
#define P_EXP 0x03500000u /* 53 binary places */

u64 p2r9g_p2r9g_b13_01_00378abc(u32 *object, s8 *object2, u32 *object3)
{
  LocalView_p2r9g_b13_01_NestedView_00378abc_2 *digits = 0;
  LocalView_p2r9g_b13_01_NestedView_00378abc_3 *delta;
  const s8 *start = object2;
  const s8 *scan = object2;
  const s8 *first;
  u64 result = 0;
  u64 scaled;
  u64 ratio;
  u64 step;
  u32 low = 0;
  u32 high = 0;
  u32 field;
  u32 value;
  u32 bound;
  u32 unit;
  s32 value_exp;
  s32 value_bits;
  s32 value_twos;
  s32 value_fives;
  s32 bound_twos;
  s32 bound_fives;
  s32 unit_twos;
  s32 common;
  s32 count = 0;
  s32 count_before_point;
  s32 used;
  s32 zeros = 0;
  s32 fraction = 0;
  s32 exponent = 0;
  s32 power;
  s32 i;
  s32 c;
  u8 negative = 0;
  u8 leading_zero = 0;
  u8 below;

  while (*scan == ' ' || (*scan >= '\t' && *scan <= '\r'))
    scan++;
  if (*scan == '-' || *scan == '+')
  {
    negative = *scan == '-';
    scan++;
  }
  if (*scan == 0)
  {
    scan = start;
    goto done;
  }
  if (*scan == '0')
  {
    leading_zero = 1;
    while (*++scan == '0')
      ;
    if (*scan == 0)
      goto done;
  }
  first = scan;
  for (; (c = *scan) >= '0' && c <= '9'; count++, scan++)
  {
    if (count < 9)
      low = low * 10 + (u32) (c - '0');
    else if (count < 16)
      high = high * 10 + (u32) (c - '0');
  }
  count_before_point = count;
  if (c == '.')
  {
    c = *++scan;
    if (count == 0)
    {
      for (; c == '0'; c = *++scan)
        zeros++;
      if (c >= '1' && c <= '9')
      {
        first = scan;
        fraction = zeros;
        zeros = 0;
      }
    }
    for (; c >= '0' && c <= '9'; c = *++scan)
    {
      zeros++;
      if (c == '0')
        continue;
      fraction += zeros;
      for (i = 1; i < zeros; i++)
      {
        if (count++ < 9)
          low *= 10;
        else if (count <= 16)
          high *= 10;
      }
      if (count++ < 9)
        low = low * 10 + (u32) (c - '0');
      else if (count <= 16)
        high = high * 10 + (u32) (c - '0');
      zeros = 0;
    }
  }
  if (c == 'e' || c == 'E')
  {
    if (count == 0 && zeros == 0 && !leading_zero)
    {
      scan = start;
      goto done;
    }
    start = scan;
    c = *++scan;
    below = c == '-';
    if (c == '-' || c == '+')
      c = *++scan;
    if (c >= '0' && c <= '9')
    {
      while (c == '0')
        c = *++scan;
      if (c >= '1' && c <= '9')
      {
        const s8 *digit = scan;
        exponent = c - '0';
        while ((c = *++scan) >= '0' && c <= '9')
          exponent = (s32) ((u32) exponent * 10u + (u32) (c - '0'));
        if (scan - digit > 8)
          exponent = 9999999;
        if (below)
          exponent = -exponent;
      }
    }
    else
    {
      scan = start;
    }
  }
  if (count == 0)
  {
    if (zeros == 0 && !leading_zero)
      scan = object2;
    goto done;
  }

  exponent -= fraction;
  if (count_before_point == 0)
    count_before_point = count;
  used = count < 16 ? count : 16;
  result = FROM_INT(low);
  if ((s32) low < 0)
    result = ADD(result, D_TWO_32);
  if (used > 9)
  {
    scaled = MUL(result, TENS(used - 9));
    result = FROM_INT(high);
    if ((s32) high < 0)
      result = ADD(result, D_TWO_32);
    result = ADD(scaled, result);
  }
  if (count < 16)
  {
    if (exponent == 0)
      goto done;
    if (exponent > 0)
    {
      if (exponent <= 22)
      {
        result = MUL(TENS(exponent), result);
        goto done;
      }
      i = 15 - count;
      if (exponent <= 22 + i)
      {
        result = MUL(TENS(i), result);
        result = MUL(result, TENS(exponent - i));
        goto done;
      }
    }
    else if (exponent >= -22)
    {
      result = DIV(result, TENS(-exponent));
      goto done;
    }
  }

  /* first approximation: result * 10 ** power */
  power = exponent + count - used;
  if (power > 0)
  {
    if ((power & 15) != 0)
      result = MUL(TENS(power & 15), result);
    power &= ~15;
    if (power > 308)
      goto overflow;
    power >>= 4;
    if (power != 0)
    {
      for (i = 0; power > 1; i++, power >>= 1)
        if ((power & 1) != 0)
          result = MUL(result, BIG_TENS(i));
      result = MUL(BIG_TENS(i), BITS(HI(result) - P_EXP, result));
      field = HI(result) & EXP_MASK;
      if (field > 0x7ca00000u)
        goto overflow;
      if (field > 0x7c900000u)
        result = D_MAX;
      else
        result = BITS(HI(result) + P_EXP, result);
    }
  }
  else if (power < 0)
  {
    power = -power;
    if ((power & 15) != 0)
      result = DIV(result, TENS(power & 15));
    power >>= 4;
    if (power >= 32)
      goto underflow;
    if (power != 0)
    {
      for (i = 0; power > 1; i++, power >>= 1)
        if ((power & 1) != 0)
          result = MUL(result, TINY_TENS(i));
      scaled = result;
      result = MUL(scaled, TINY_TENS(i));
      if (FUN_0036da08(LO(result), HI(result), 0, 0) == 0)
      {
        result = MUL(TINY_TENS(i), ADD(scaled, scaled));
        if (FUN_0036da08(LO(result), HI(result), 0, 0) == 0)
          goto underflow;
        result = 1;
      }
    }
  }

  digits = FUN_0037d488(object, (void *) (__UINTPTR_TYPE__) first, count_before_point, count, low);
  for (;;)
  {
    bound = (u32) (__UINTPTR_TYPE__) FUN_0037e260(object, digits->u32_4);
    FUN_8369_00375a88(PTR(bound + 0xc), (u8 *) digits + 0xc, (u32) digits->s32_10 * 4 + 8);
    value = (u32) (__UINTPTR_TYPE__) FUN_0037df40(object, 0, LO(result), HI(result), &value_exp, &value_bits);
    unit = FUN_0037d5fc(object, 1);
    value_twos = value_fives = exponent < 0 ? -exponent : 0;
    bound_twos = bound_fives = exponent < 0 ? 0 : exponent;
    if (value_exp >= 0)
      value_twos += value_exp;
    else
      bound_twos -= value_exp;
    unit_twos = value_twos;
    i = value_exp + value_bits - 1 < -1022 ? value_exp + 1075 : 54 - value_bits;
    value_twos += i;
    bound_twos += i;
    common = value_twos < bound_twos ? value_twos : bound_twos;
    if (common > unit_twos)
      common = unit_twos;
    if (common > 0)
    {
      value_twos -= common;
      bound_twos -= common;
      unit_twos -= common;
    }
    if (value_fives > 0)
    {
      u32 product;
      unit = FUN_0037d874(object, unit, (u32) value_fives);
      product = (u32) FUN_0037d630(object, unit, PTR(value));
      FUN_fixa77b0d_0037e318(object, value);
      value = product;
    }
    if (value_twos > 0)
      value = (u32) FUN_0037d9b4(object, value, (u32) value_twos);
    if (bound_fives > 0)
      bound = FUN_0037d874(object, bound, (u32) bound_fives);
    if (bound_twos > 0)
      bound = (u32) FUN_0037d9b4(object, bound, (u32) bound_twos);
    if (unit_twos > 0)
      unit = (u32) FUN_0037d9b4(object, unit, (u32) unit_twos);
    delta = FUN_0037db70(object, value, PTR(bound));
    below = delta->s32_c != 0;
    delta->s32_c = 0;
    i = FUN_0037db0c(delta, unit);
    if (i < 0)
    {
      /* less than half a unit off: right, unless the unit halves just below a power of two */
      if (below || LO(result) != 0 || (HI(result) & FRAC_MASK) != 0)
        break;
      delta = FUN_035d_0037d9b4(object, delta, 1);
      if (FUN_0037db0c(delta, unit) > 0)
        result = BITS(((HI(result) & EXP_MASK) - EXP_ONE) | FRAC_MASK, 0xffffffffu);
      break;
    }
    if (i == 0)
    {
      /* exactly half a unit off: round to even */
      if (below)
      {
        if ((HI(result) & FRAC_MASK) == FRAC_MASK && LO(result) == 0xffffffffu)
        {
          result = BITS((HI(result) & EXP_MASK) + EXP_ONE, 0);
          break;
        }
      }
      else if ((HI(result) & FRAC_MASK) == 0 && LO(result) == 0)
      {
        result = BITS(((HI(result) & EXP_MASK) - EXP_ONE) | FRAC_MASK, 0xffffffffu);
        break;
      }
      if ((LO(result) & 1) == 0)
        break;
      if (below)
      {
        result = ADD(ULP(result), result);
      }
      else
      {
        result = SUB(result, ULP(result));
        if (FUN_0036da08(LO(result), HI(result), 0, 0) == 0)
          goto underflow_free;
      }
      break;
    }
    ratio = FUN_0037e0e0(delta, unit);
    if ((s32) FUN_0036dc58(PTR(ratio), HI(ratio), LO(D_TWO), HI(D_TWO)) <= 0)
    {
      if (below)
      {
        ratio = step = D_ONE;
      }
      else if (LO(result) != 0 || (HI(result) & FRAC_MASK) != 0)
      {
        if (result == 1)
          goto underflow_free;
        ratio = D_ONE;
        step = NEGATE(D_ONE);
      }
      else
      {
        if ((s32) FUN_0036dbd0(PTR(ratio), HI(ratio), LO(D_ONE), HI(D_ONE)) < 0)
          ratio = D_HALF;
        else
          ratio = MUL(ratio, D_HALF);
        step = NEGATE(ratio);
      }
    }
    else
    {
      ratio = MUL(ratio, D_HALF);
      step = below ? ratio : NEGATE(ratio);
    }
    field = HI(result) & EXP_MASK;
    if (field == 0x7fe00000u)
    {
      scaled = BITS(HI(result) - P_EXP, result);
      scaled = ADD(scaled, MUL(step, ULP(scaled)));
      if ((HI(scaled) & EXP_MASK) >= 0x7ca00000u)
      {
        if (result == D_MAX)
          goto overflow_free;
        result = D_MAX;
        goto next;
      }
      result = BITS(HI(scaled) + P_EXP, scaled);
    }
    else
    {
      if (field <= 0x03400000u && (s32) FUN_0036db30(LO(ratio), PTR(HI(ratio)), LO(D_ONE), HI(D_ONE)) >= 0)
      {
        step = FROM_INT(TO_INT(ADD(ratio, D_HALF)));
        if (!below)
          step = NEGATE(step);
      }
      result = ADD(MUL(step, ULP(result)), result);
    }
    if (field == (HI(result) & EXP_MASK))
    {
      /* stop when the next step cannot change the rounding */
      ratio = SUB(ratio, FROM_INT(TO_INT(ratio)));
      if (below || LO(result) != 0 || (HI(result) & FRAC_MASK) != 0)
      {
        if ((s32) FUN_0036dbd0(PTR(ratio), HI(ratio), LO(D_JUST_BELOW_HALF), HI(D_JUST_BELOW_HALF)) < 0 ||
            (s32) FUN_0036da90(PTR(ratio), HI(ratio), LO(D_JUST_ABOVE_HALF), HI(D_JUST_ABOVE_HALF)) > 0)
          break;
      }
      else if ((s32) FUN_0036dbd0(PTR(ratio), HI(ratio), LO(D_JUST_BELOW_QUARTER), HI(D_JUST_BELOW_QUARTER)) < 0)
      {
        break;
      }
    }
    next:
    FUN_fixa77b0d_0037e318(object, value);
    FUN_fixa77b0d_0037e318(object, bound);
    FUN_fixa77b0d_0037e318(object, unit);
    FUN_0037e318(object, delta);
  }
  goto release;

  underflow:
  *object = 0x22; /* ERANGE */
  result = 0;
  goto done;
  overflow:
  *object = 0x22;
  result = D_HUGE;
  goto done;
  underflow_free:
  *object = 0x22;
  result = 0;
  goto release;
  overflow_free:
  *object = 0x22;
  result = D_HUGE;
  release:
  FUN_fixa77b0d_0037e318(object, value);
  FUN_fixa77b0d_0037e318(object, bound);
  FUN_fixa77b0d_0037e318(object, unit);
  FUN_0037e318(object, digits);
  FUN_0037e318(object, delta);
  done:
  if (object3 != 0)
    *object3 = (u32) (__UINTPTR_TYPE__) scan;
  return negative ? NEGATE(result) : result;
}
