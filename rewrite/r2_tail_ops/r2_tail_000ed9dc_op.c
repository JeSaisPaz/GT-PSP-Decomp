/* GT PSP EBOOT 0x000ed9dc - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000ed9dc_op(GenObj_tailfin_arg0_5c3159 *ctx, GenObj_tailfin_arg1_41449e *ctx_b, u32 arg_c)
{
  const void *source = GT_LOAD_P(GenObj_tailfin_GenObjNest_000ed9dc_1, ctx->f_0);
  if (arg_c == 1)
  {
    __builtin_memcpy(ctx_b, source, 1);
  }
  else if (arg_c == 2)
  {
    __builtin_memcpy(ctx_b, source, 2);
  }
  else if (arg_c == 4)
  {
    __builtin_memcpy(ctx_b, source, 4);
  }
  else if (arg_c == 8)
  {
    __builtin_memcpy(ctx_b, source, 8);
  }
  else
  {
    r2_fn_c_00375a88(ctx_b, source, arg_c);
  }
  GT_STORE_P(ctx->f_0_ptr2 , (((void *)(((u8 *)(GT_LOAD_P(GenObj_tailfin_GenObjNest_000ed9dc_1, ctx->f_0))) + (arg_c)))));
  return;
}
