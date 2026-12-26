/* GT PSP EBOOT 0x000b6628 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wunused-variable"

static __inline__ void r2zb_store_f32(u8 *p, float f)
{
  union { float fv; u32 uv; } cv;
  cv.fv = f;
  p[0] = ((u8)( cv.uv));
  p[1] = ((u8)( (cv.uv >> 8)));
  p[2] = ((u8)( (cv.uv >> 16)));
  p[3] = ((u8)( (cv.uv >> 24)));
}

void r2_tail_000b6628_op(GenObj_t18_arg0_2ca8db *ctx, GenObj_t18_arg1_38add4 *ctx_b)
{
  u8 *ref;
  u8 status;
  GenObj_t18_000b6628_ptr2 *item;
  u8 status_b;
  GenObj_t18_000b6628_ptr3 *item_b;
  u32 index;
  s32 index_b;
  u32 status_c;
  float fvalue;
  float fvalue2;
  u8 *dstb;
  const u8 *srcb;
  fvalue = 100.0f;
  r2_fn_a_00332018(ctx, 0, 700);
  ctx->f_0 = ctx_b->f_0;
  ctx->f_1 = ctx_b->f_1;
  ctx->f_2 = ctx_b->f_2;
  status_b = ctx_b->f_3;
  ctx->f_9 = 0;
  ctx->f_7c = GenBitsF32(((u32)( 0)));
  ctx->f_84 = GenBitsF32(((u32)( 0)));
  ctx->f_8c = GenBitsF32(((u32)( 0)));
  ctx->f_88 = GenBitsF32(((u32)( 0)));
  ctx->f_4 = GenDivF((float) status_b, fvalue);
  if (ctx_b->f_28 == '\0')
  {
    status = ctx_b->f_29;
  }
  else
  {
    ctx->f_9 = 1;
    ctx->f_7c = GenMulF((float) (((u8)( ctx_b->f_2b))), 0.1f);
    ctx->f_84 = GenMulF((float) (((u8)( ctx_b->f_2c))), 0.1f);
    status = ctx_b->f_29;
  }
  status_b = ctx->f_9;
  if (status != '\0')
  {
    status_b = status_b | 2;
    ctx->f_9 = status_b;
  }
  if (ctx_b->f_2a != '\0')
  {
    status_b = status_b | 4;
    ctx->f_9 = status_b;
  }
  if (status_b == 0)
  {
    status = ctx_b->f_30;
  }
  else
  {
    ctx->f_88 = GenMulF((float) (((u8)( ctx_b->f_2d))), 0.1f);
    ctx->f_8c = GenMulF((float) (((u8)( ctx_b->f_2e))), 0.1f);
    status = ctx_b->f_30;
  }
  ctx->f_c = status;
  if (status != '\0')
  {
    ctx->f_90 = GenMulF((float) (((u8)( ctx_b->f_31))), 0.01f);
    ctx->f_94 = GenMulF((float) (((u8)( ctx_b->f_32))), 0.01f);
  }
  ctx->f_d = ctx_b->f_34;
  ctx->f_98 = GenMulF((float) (((u8)( ctx_b->f_35))), 0.01f);
  ctx->f_8 = ctx_b->f_24;
  ctx->f_78 = GenMulF((float) (((u8)( ctx_b->f_25))), 0.1f);
  ctx->f_14 = (float) (((u8)( ctx_b->f_9)));
  ctx->f_18 = (float) (((u8)( ctx_b->f_a)));
  ctx->f_1c = GenMulF((float) (((u8)( ctx_b->f_b))), 0.1f);
  ctx->f_20 = GenMulF((float) (((u8)( ctx_b->f_c))), 0.1f);
  ctx->f_24 = GenMulF((float) (((u8)( ctx_b->f_d))), 0.1f);
  ctx->f_28 = GenMulF((float) (((u8)( ctx_b->f_e))), 0.1f);
  ctx->f_30 = GenMulF((float) (((u8)( ctx_b->f_10))), 0.1f);
  ctx->f_34 = GenMulF((float) (((u8)( ctx_b->f_11))), 0.1f);
  ctx->f_38 = GenMulF((float) (((u8)( ctx_b->f_12))), 0.1f);
  ctx->f_3c = GenMulF((float) (((u8)( ctx_b->f_13))), 0.1f);
  ctx->f_40 = GenMulF((float) (((u8)( ctx_b->f_14))), 0.1f);
  ctx->f_44 = GenMulF((float) (((u8)( ctx_b->f_15))), 0.1f);
  ctx->f_48 = GenMulF((float) (((u8)( ctx_b->f_16))), 0.1f);
  status_b = ctx_b->f_1c;
  ctx->f_e = 0;
  ctx->f_60 = GenMulF((float) status_b, 0.01f);
  ctx->f_9c = GenDivF((float) (((u8)( ctx_b->f_39))), fvalue);
  ctx->f_a0 = GenDivF((float) (((u8)( ctx_b->f_3a))), fvalue);
  ctx->f_a4 = GenDivF((float) (((u8)( ctx_b->f_3b))), -100.0f);
  ctx->f_a8 = GenDivF((float) (((u8)( ctx_b->f_3c))), -100.0f);
  ctx->f_ac = GenDivF((float) (((u8)( ctx_b->f_3d))), fvalue);
  ctx->f_b0 = GenDivF((float) (((u8)( ctx_b->f_3e))), fvalue);
  r2_fn_00142734((((void *)( ctx))) + 0xb4, 2, &ctx->f_9c, &ctx->f_a4, 0, 0);
  r2_fn_00142734((((void *)( ctx))) + 0xc0, 2, &ctx->f_9c, &ctx->f_ac, 0, 0);
  ctx->f_f = 0;
  ctx->f_cc = GenDivF((float) (((u8)( ctx_b->f_40))), fvalue);
  ctx->f_d0 = GenDivF((float) (((u8)( ctx_b->f_41))), fvalue);
  ctx->f_d4 = GenDivF((float) (((u8)( ctx_b->f_42))), -100.0f);
  ctx->f_d8 = GenDivF((float) (((u8)( ctx_b->f_43))), -100.0f);
  ctx->f_dc = GenDivF((float) (((u8)( ctx_b->f_44))), fvalue);
  ctx->f_e0 = GenDivF((float) (((u8)( ctx_b->f_45))), fvalue);
  r2_fn_00142734((((void *)( ctx))) + 0xe4, 2, (((void *)( ctx))) + 0xcc, (((void *)( ctx))) + 0xd4, 0, 0);
  r2_fn_00142734((((void *)( ctx))) + 0xf0, 2, (((void *)( ctx))) + 0xcc, (((void *)( ctx))) + 0xdc, 0, 0);
  ctx->f_fc = GenDivF((float) (((u8)( ctx_b->f_46))), fvalue);
  status_c = ((u32)( (((u8)( ctx_b->f_47)))));
  if (status_c != 0)
  {
    index = 0;
    dstb = ((u8 *)( ctx));
    srcb = ((const u8 *)( ctx_b));
    while (index < status_c)
    {
      r2zb_store_f32(dstb + 0x100 + index * 4, GenDivF((float) srcb[0x48 + index], 100.0f));
      r2zb_store_f32(dstb + 0x130 + index * 4, GenDivF((float) srcb[0x54 + index], 100.0f));
      index = index + 1;
    }
  }
  r2_fn_00142734((((void *)( ctx))) + 0x160, status_c, (((void *)( ctx))) + 0x100, (((void *)( ctx))) + 0x130, 0, 0);
  index_b = 0;
  ctx->f_198 = GenDivF((float) (((u8)( ctx_b->f_60))), 100.0f);
  ctx->f_19c = GenDivF((float) (((u8)( ctx_b->f_61))), 100.0f);
  ctx->f_1a0 = GenMulF((float) (((u8)( ctx_b->f_62))), 0.2777778f);
  ctx->f_1a4 = GenMulF((float) (((u8)( ctx_b->f_63))), 0.2777778f);
  ctx->f_1a8 = GenDivF((float) (((u8)( ctx_b->f_64))), 100.0f);
  ctx->f_1ac = GenDivF((float) (((u8)( ctx_b->f_65))), 100.0f);
  dstb = ((u8 *)( ctx));
  srcb = ((const u8 *)( ctx_b));
  while (index_b < 6)
  {
    r2zb_store_f32(dstb + 0x1b0 + index_b * 4, GenDivF((float) srcb[0x66 + index_b], 100.0f));
    r2zb_store_f32(dstb + 0x1c8 + index_b * 4, GenDivF((float) srcb[0x6c + index_b], 100.0f));
    r2zb_store_f32(dstb + 0x1e0 + index_b * 4, GenDivF((float) srcb[0x72 + index_b], 100.0f));
    r2zb_store_f32(dstb + 0x1f8 + index_b * 4, GenDivF((float) srcb[0x78 + index_b], 100.0f));
    r2zb_store_f32(dstb + 0x210 + index_b * 4, GenDivF((float) srcb[0x7e + index_b], 100.0f));
    index_b = index_b + 1;
  }
  r2_fn_00142734((((void *)( ctx))) + 0x228, 6, (((void *)( ctx))) + 0x1b0, (((void *)( ctx))) + 0x1c8, 0, 0);
  r2_fn_00142734((((void *)( ctx))) + 0x234, 6, (((void *)( ctx))) + 0x1b0, (((void *)( ctx))) + 0x1e0, 0, 0);
  r2_fn_00142734((((void *)( ctx))) + 0x240, 6, (((void *)( ctx))) + 0x1b0, (((void *)( ctx))) + 0x1f8, 0, 0);
  r2_fn_00142734((((void *)( ctx))) + 0x24c, 6, (((void *)( ctx))) + 0x1b0, (((void *)( ctx))) + 0x210, 0, 0);
  index_b = 0;
  fvalue2 = 100.0f;
  ctx->f_258 = GenDivF((float) (((u8)( ctx_b->f_84))), 100.0f);
  dstb = ((u8 *)( ctx));
  srcb = ((const u8 *)( ctx_b));
  while (index_b < 4)
  {
    r2zb_store_f32(dstb + 0x25c + index_b * 4, GenDivF((float) srcb[0x88 + index_b], 100.0f));
    r2zb_store_f32(dstb + 0x26c + index_b * 4, GenDivF((float) srcb[0x8c + index_b], 100.0f));
    index_b = index_b + 1;
  }
  r2_fn_00142734((((void *)( ctx))) + 0x27c, 4, (((void *)( ctx))) + 0x25c, (((void *)( ctx))) + 0x26c, 0, 0);
  index_b = 0;
  ctx->f_288 = GenDivF((float) (((u8)( ctx_b->f_86))), fvalue2);
  ctx->f_28c = GenDivF((float) (((u8)( ctx_b->f_87))), fvalue2);
  dstb = ((u8 *)( ctx));
  srcb = ((const u8 *)( ctx_b));
  while (index_b < 4)
  {
    r2zb_store_f32(dstb + 0x290 + index_b * 4, GenDivF((float) srcb[0x90 + index_b], 100.0f));
    r2zb_store_f32(dstb + 0x2a0 + index_b * 4, GenDivF((float) srcb[0x94 + index_b], 100.0f));
    index_b = index_b + 1;
  }
  r2_fn_00142734((((void *)( ctx))) + 0x2b0, 4, (((void *)( ctx))) + 0x290, (((void *)( ctx))) + 0x2a0, 0, 0);
  return;
}
