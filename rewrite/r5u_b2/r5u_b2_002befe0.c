/* GT PSP EBOOT 0x002befe0 - query stream state into local byte */
#include "r5u_b2.h"

u32 r5u_b2_002befe0(R5uB2Ctx_002befe0 *ctx)
{
  u8 local[16];
  local[0] = 0;
  if (GT_LOAD_P(void, ctx->f_4) != 0)
  {
    local[0] = 0;
    GT_LOAD_FN(GtFn_R5uB2Vt_002befe0_f_40, GT_LOAD_P(R5uB2Vt_002befe0, GT_LOAD_P(R5uB2Obj_002befe0, ctx->f_0)->f_0)->f_40)(GT_LOAD_P(R5uB2Obj_002befe0, ctx->f_0), GT_LOAD_P(void, ctx->f_4), local, 0, 0, *((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) ctx) + 0x0)))) + 0x0)))) + 0x40)));
  }
  return (u8) (local[0]);
}
