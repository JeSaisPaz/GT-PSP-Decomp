/* GT PSP EBOOT 0x000cdbd0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r2_rem_000cdbd0_op(float fvalue, GenObj_rem_arg1_3a2da4 *object2, GenObj_rem_arg2_c70445 *value3, u32 value4, void *value5, u32 value6_word)
{
  u8 value6 = (u8) value6_word;
  GenFrame_000cdbd0 frame;
  float *handle;
  float *handle2;
  s32 offset;
  float fvalue2;
  float fvalue3;
  value3->f_4 = GenAddF(value3->f_4, 3.0f);
  frame.f_48[2] = GenBitsF32(0xffffffffu);
  frame.f_48[1] = 0.0f;
  frame.f_48[0] = (float) gen_callee_e8657b_000f7a1c(value5, value3, ((float *)(void *)(((u8 *)(frame.f_48)) + (4))));
  if (0.0f <= frame.f_48[0])
  {
    frame.f_4c = 0.0f;
    handle = frame.f_48;
    if (frame.f_48[0] <= 0.0f)
    {
      handle = &frame.f_4c;
    }
    frame.f_50 = 0.0f;
    handle2 = frame.f_48;
    object2->f_0 = *handle;
    if (frame.f_48[0] <= 0.0f)
    {
      handle2 = &frame.f_50;
    }
    fvalue3 = object2->f_0;
    object2->f_4 = *handle2;
    fvalue2 = gen_callee_5a8fe0_000f6fd8(value5);
    fvalue3 = (float) gen_callee_15f37f_000f7100(fvalue3, fvalue2, value5, 0);
    if (0.0f < fvalue3)
    {
      object2->f_1c = 1.4013e-45f;
      object2->f_10 = 1.4013e-45f;
      object2->f_14 = 1.4013e-45f;
      object2->f_18 = 1.4013e-45f;
    }
  }
  if (fvalue != 0.0f)
  {
    fvalue3 = (float) gen_callee_67eae9_000f7028(value5);
    fvalue3 = GenDivF(fvalue, fvalue3);
    fvalue3 = gt_fpu_from_bits((u32) (gt_fpu_trunc_w(fvalue3) + (0.0f < fvalue)));
    object2->f_10 = fvalue3;
    object2->f_1c = fvalue3;
    object2->f_18 = fvalue3;
    object2->f_14 = fvalue3;
  }
  if (value6 == '\x01')
  {
    object2->f_1c = 0.0f;
    object2->f_18 = 0.0f;
    object2->f_14 = 0.0f;
    object2->f_10 = 0.0f;
    fvalue3 = object2->f_0;
  }
  else
  {
    fvalue3 = object2->f_0;
  }
  fvalue3 = gt_fpu_from_bits(gen_callee_21ecd6_000f71b4(fvalue3, value5));
  object2->f_30 = fvalue3;
  object2->f_2c = fvalue3;
  fvalue3 = gt_fpu_from_bits((u32) gen_callee_7bcc94_000ce01c(value4));
  object2->f_70 = fvalue3;
  offset = 0;
  do
  {
    offset = offset + 1;
    object2->f_184 = 156703.98f;
    object2 = (void *) (&object2->f_4);
  }
  while (offset != 4);
  return;
}
