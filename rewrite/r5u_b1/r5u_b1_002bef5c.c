/* GT PSP EBOOT 0x002bef5c - enable context and call slot 0x30 */
#include "r5u_b1.h"

void r5u_b1_002bef5c(R5uB1Ctx_002bef5c *ctx)
{
  if (GT_LOAD_P(void, ctx->f_4) == 0)
  {
    return;
  }
  ctx->f_8 = 1;
  GT_LOAD_FN(GtFn_R5uB1Vt_002bef5c_f_30, GT_LOAD_P(R5uB1Vt_002bef5c, GT_LOAD_P(R5uB1Obj_002bef5c, ctx->f_0)->f_0)->f_30)(GT_LOAD_P(R5uB1Obj_002bef5c, ctx->f_0), GT_LOAD_P(void, ctx->f_4), 1);
}
