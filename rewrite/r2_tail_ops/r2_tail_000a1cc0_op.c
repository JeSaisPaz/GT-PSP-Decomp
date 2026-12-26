/* GT PSP EBOOT 0x000a1cc0 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a1cc0_op(GenObj_tail_arg0_d5b46f *ctx, void *object2, void *object3, void *object4, void *object5, void *object6)
{
  r2_fn_00140aac(GT_LOAD_P(GenObj_tail_GenObjNest_000a1cc0_1, ctx->f_0)->f_4c8 + 0x690, object2, object3, object4, object5, object6);
  return;
}
