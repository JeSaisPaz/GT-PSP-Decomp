/* GT PSP EBOOT 0x000c4330 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000c4330_op(GenObj_t16_arg0_07409f *ctx, u32 arg_b)
{
  s32 index;
  float fvalue;
  if ((((ctx->f_4 == 0) || ((((s8)( ctx->f_8))) == '\0')) || (GT_LOAD_P(GenObj_t16_GenObjNest_000c4330_1, ctx->f_0) == 0)) || (ctx->f_c < 0))
  {
    return;
  }
  r2_fn_0035311c(0x481);
  r2_fn_00354874(0x6f);
  r2_fn_0035477c(GenBitsF32(((u32)( 0x3d4ccccd))), 6);
  r2_fn_00350fb8(0x6a);
  r2_fn_00350fb8(100);
  r2_fn_00350fb8(0x78);
  r2_fn_00354874(0x8002);
  r2_fn_00354874(0x70);
  r2_fn_00350fb8(0x6c);
  r2_fn_00354a74(0);
  r2_fn_00354ad0(1, 1, 1, 1);
  r2_fn_00350fb8(0x6d);
  r2_fn_00351aac(0, 1);
  r2_fn_00351aac(2, 0x8000);
  r2_fn_00351aac(1, 0);
  r2_fn_00351aac(5, 1);
  r2_fn_00351aac(6, 1);
  r2_fn_00351aac(4, 1);
  r2_fn_00351aac(3, 1);
  index = 0;
  r2_fn_00351b90();
  r2_fn_003544d0(0x400, 0x302, 0x303);
  r2_fn_00354874(2);
  r2_fn_002f2ce0(GT_LOAD_P(GenObj_t16_GenObjNest_000c4330_1, ctx->f_0)->f_18 + (ctx->f_c * 0x98), 0);
  fvalue = (float) ctx->f_c4;
  do
  {
    if (0.0f <= fvalue)
    {
      r2_fn_000c3948(ctx, (((void *)( ctx))) + 0x44, 1);
      r2_fn_000c3948(ctx, (((void *)( ctx))) + 0x84, 0);
      fvalue = (float) ctx->f_c4;
    }
    do
    {
      index = index + 1;
      if (3 < index)
      {
        if ((0.0f <= fvalue) && (((float) ctx->f_148) < 0.0f))
        {
          r2_fn_a_00350fb8(2, 0x302);
          r2_fn_000c4130(ctx, arg_b);
        }
        r2_fn_003544d0(0x400, 0x302, 0x303);
        if ((0.0f <= ((float) ctx->f_c4)) && (0.0f <= ((float) ctx->f_148)))
        {
          r2_fn_00350fb8(2);
          r2_fn_000c3d50(GenBitsF32(((u32)( 0x3e99999a))), ctx, arg_b);
        }
        r2_fn_00350fb8(0x8002);
        r2_fn_00354a74(1);
        r2_fn_00354874(0x6a);
        r2_fn_002f7ef4();
        return;
      }
    }
    while (index != 0);
  }
  while (1);
}
