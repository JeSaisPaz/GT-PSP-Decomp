/* GT PSP EBOOT 0x000b6534 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000b6534_op(GenObj_tailfin_arg0_86d5ca *ctx, GenObj_tailfin_arg1_41449e *ctx_b, u32 arg_c)
{
  void *ref;
  u32 slot;
  if (arg_c == 2)
  {
    *(u16 *) (void *) ctx_b = *(u16 *) GT_LOAD_P(void, ctx->f_0);
    goto label_1;
  }
  if (arg_c < 3)
  {
    if (arg_c == 1)
    {
      *(u8 *) (void *) ctx_b = *(u8 *) GT_LOAD_P(void, ctx->f_0);
      goto label_1;
    }
    ref = GT_LOAD_P(GenObj_tailfin_GenObjNest_000b6534_1, ctx->f_0);
  }
  else
  {
    if (arg_c == 4)
    {
      GT_STORE_P(ctx_b->f_0_ptr2 , ((void *)( GT_LOAD_P(void, GT_LOAD_P(GenObj_tailfin_GenObjNest_000b6534_1, ctx->f_0)->f_0))));
      goto label_1;
    }
    if (arg_c == 8)
    {
      slot = (((u32 *)( (((void *)( GT_LOAD_P(GenObj_tailfin_GenObjNest_000b6534_1, ctx->f_0)))))))[1];
      GT_STORE_P(ctx_b->f_0_ptr2 , ((void *)( GT_LOAD_P(void, GT_LOAD_P(GenObj_tailfin_GenObjNest_000b6534_1, ctx->f_0)->f_0))));
      ctx_b->f_4 = slot;
      goto label_1;
    }
    ref = GT_LOAD_P(GenObj_tailfin_GenObjNest_000b6534_1, ctx->f_0);
  }
  r2_fn_c_00375a88(ctx_b, ref, arg_c);
  label_1:
  GT_STORE_P(ctx->f_0_ptr2 , (((void *)(((u8 *)(GT_LOAD_P(GenObj_tailfin_GenObjNest_000b6534_1, ctx->f_0))) + (arg_c)))));

  return;
}
