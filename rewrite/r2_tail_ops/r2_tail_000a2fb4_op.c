/* GT PSP EBOOT 0x000a2fb4 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a2fb4_op(GenObj_tail_arg0_0c3bd7 *ctx)
{
  GenFrame_000a2fb4 frame;
  s32 status;
  float fvalue;
  u64 outcome;
  outcome = r2_fn_0012e558((((void *)( ((((void *)( GT_LOAD_P(GenObj_tail_GenObjNest_000a2fb4_1, ctx->f_0)))) + (GT_LOAD_P(GenObj_tail_GenObjNest_000a2fb4_1, ctx->f_0)->f_8 * 0x180))))) + 0x38);
  r2_fn_000a21a4(ctx);
  r2_fn_000a1a48(ctx, frame.f_2c, frame.f_30);
  GT_LOAD_P(GenObj_tail_GenObjNest_000a2fb4_1, ctx->f_0)->f_4ba = (((u16)( (((((s32)( GenMulF(frame.f_2c[0], 10.0f)))) & 0xffU) << 8)))) | ((((u16)( ((((u32)( (((s32)( GenMulF(frame.f_2c[0], 10.0f))))))) >> 8)))) & 0xff);
  fvalue = (float) r2_fn_000a1ae4(ctx);
  GT_LOAD_P(GenObj_tail_GenObjNest_000a2fb4_1, ctx->f_0)->f_4bc = (((u16)( (((((s32)( GenMulF(fvalue, 10000.0f)))) & 0xffU) << 8)))) | ((((u16)( ((((u32)( (((s32)( GenMulF(fvalue, 10000.0f))))))) >> 8)))) & 0xff);
  r2_fn_000a1a0c(ctx);
  status = r2_fn_0012cebc(((s32)( outcome)), ((s32)( ((((u64)( outcome))) >> 0x20))), frame.f_30, frame.f_2c);
  if (status == 0)
  {
    GT_LOAD_P(GenObj_tail_GenObjNest_000a2fb4_1, ctx->f_0)->f_4be = 0xffff;
  }
  else
  {
    GT_LOAD_P(GenObj_tail_GenObjNest_000a2fb4_1, ctx->f_0)->f_4be = (((u16)( (((gt_fpu_bits(frame.f_2c[0])) & 0xff) << 8)))) | ((((u16)( ((gt_fpu_bits(frame.f_2c[0])) >> 8)))) & 0xff);
  }
  return;
}
