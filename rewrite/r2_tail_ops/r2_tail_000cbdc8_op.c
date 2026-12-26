/* GT PSP EBOOT 0x000cbdc8 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000cbdc8_op(GenObj_tailfin_arg0_b8b7c8 *ctx)
{
  u8 status;
  GenObj_tailfin_000cbdc8_tmp *ref;
  u32 status_b;
  void *item;
  ctx->f_98 = 2;
  ctx->f_9c = 0;
  r2_fn_000cad68(ctx);
  r2_fn_000caa34(ctx);
  r2_fn_000caa60(ctx);
  ctx->f_140 = 0;
  ctx->f_144 = 0;
  ctx->f_148 = 0;
  ctx->f_14c = 0;
  ctx->f_150 = 0;
  ctx->f_154 = 0;
  ref = ((GenObj_tailfin_000cbdc8_tmp *)( r2_fn_b_000d6788(GT_LOAD_P(GenObj_tailfin_GenObjNest_000cbdc8_1, ctx->f_0), ctx->f_10)));
  ctx->f_158 = GenBitsF32(((u32)( ref->f_c)));
  item = r2_fn_a_000fa2fc(GT_LOAD_P(s32, ctx->f_c));
  if (item != 0)
  {
    item = r2_fn_a_000f9a60(item);
    GT_STORE_P(ctx->f_124_ptr3 , ((void *)( item)));
  }
  if (ctx->f_95 != '\0')
  {
    ctx->f_124 = 1;
  }
  r2_fn_000cb328(ctx);
  item = r2_fn_000944c4(GT_LOAD_P(GenObj_tailfin_GenObjNest_000cbdc8_1, ctx->f_0)->f_14c, ctx->f_10, 0);
  if (item != 0)
  {
    status = ctx->f_a4;
    status_b = r2_fn_00093014((((void *)( item))) + 0x20);
    if (status != status_b)
    {
      ctx->f_a0 = 0;
    }
    if (ctx->f_a5 != ctx->f_95)
    {
      ctx->f_a0 = 0;
    }
  }
  return;
}
