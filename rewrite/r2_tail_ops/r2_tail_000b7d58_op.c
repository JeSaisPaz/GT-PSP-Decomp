/* GT PSP EBOOT 0x000b7d58 - adapted operation */
#include "r2_tail_ops.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wunused-variable"

float r2_tail_000b7d58_op(u32 arg, GenObj_tailfin_arg1_35d3f7 *arg_b, u32 *ctx_c)
{
  GenObj_tailfin_000b7d58_tmp *ref;
  float fvalue;
  s32 status;
  GenObj_tailfin_000b7cf8_tmp *item;
  (void) arg;
  status = r2_fn_000b7c40(arg_b);
  fvalue = GenBitsF32(((u32)( 0)));
  if (status != 0)
  {
    if (ctx_c != 0)
    {
      item = r2_fn_000b7c70(arg_b, 0);
      *ctx_c = item->f_14;
    }
    fvalue = gt_fpu_from_bits(GT_LOAD_P(GenObj_tailfin_GenObjNest_000b7d58_1, arg_b->f_24)->f_18_u32);
  }
  return fvalue;
}
