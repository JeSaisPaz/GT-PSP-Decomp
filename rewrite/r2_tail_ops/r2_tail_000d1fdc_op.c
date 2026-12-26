/* GT PSP EBOOT 0x000d1fdc - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000d1fdc_op(GenObj_t07_arg0_9161ff *ctx, u32 arg_b, u32 arg_c)
{
  u32 slot;
  u32 outcome;
  u32 slot_b;
  slot_b = GT_LOAD_P(GenObj_t07_GenObjNest_000d1fdc_1, ctx->f_0)->f_28;
  slot = GT_LOAD_P(GenObj_t07_GenObjNest_000d1fdc_1, ctx->f_0)->f_2c;
  outcome = r2_fn_0012d2dc((((slot << 0x18) | (((slot >> 8) & 0xff) << 0x10)) | (((slot >> 0x10) & 0xff) << 8)) | (slot >> 0x18), (((slot_b << 0x18) | (((slot_b >> 8) & 0xff) << 0x10)) | (((slot_b >> 0x10) & 0xff) << 8)) | (slot_b >> 0x18));
  r2_fn_0033367c(gt_ptr_from_u32(arg_b), arg_c, r2_str_0049caac, outcome);
  return;
}
