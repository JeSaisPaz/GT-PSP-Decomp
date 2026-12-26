/* GT PSP EBOOT 0x000b1e68 - adapted operation */
#include "r2_tail_ops.h"

GenObj_t08_arg0_0e669a *r2_tail_000b1e68_op(GenObj_t08_arg0_0e669a *ctx, GenObj_t08_arg1_babb7a *ctx_b)
{
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  fvalue = ctx_b->f_190;
  fvalue2 = ctx_b->f_8;
  fvalue4 = ctx_b->f_18;
  fvalue3 = ctx_b->f_194;
  fvalue6 = ctx_b->f_28;
  fvalue5 = ctx_b->f_38;
  ctx->f_0 = GenAddF(GenAddF(GenAddF(GenMulF(fvalue, ctx_b->f_0), GenMulF(ctx_b->f_10, 0.0f)), GenMulF(fvalue3, ctx_b->f_20)), ctx_b->f_30);
  ctx->f_4 = GenAddF(GenAddF(GenAddF(GenMulF(fvalue, fvalue2), GenMulF(fvalue4, 0.0f)), GenMulF(fvalue3, fvalue6)), fvalue5);
  return ctx;
}
