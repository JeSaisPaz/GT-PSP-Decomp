/* GT PSP EBOOT 0x002bef90 - call context slot 0x34 */
#include "r5u_b1.h"

void r5u_b1_002bef90(R5uB1Ctx_002bef5c *ctx, float fvalue2)
{
  if (GT_LOAD_P(void, ctx->f_4) == 0)
  {
    return;
  }
  GT_LOAD_FN(GtFn_R5uB1Vt_002bef5c_f_34, GT_LOAD_P(R5uB1Vt_002bef5c, GT_LOAD_P(R5uB1Obj_002bef5c, ctx->f_0)->f_0)->f_34)(GT_LOAD_P(R5uB1Obj_002bef5c, ctx->f_0), GT_LOAD_P(void, ctx->f_4), fvalue2);
}
