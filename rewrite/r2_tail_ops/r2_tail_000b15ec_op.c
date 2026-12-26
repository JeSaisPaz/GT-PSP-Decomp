/* GT PSP EBOOT 0x000b15ec - adapted operation */
#include "r2_tail_ops.h"
#include "../include/gt_fpu.h"

void r2_tail_000b15ec_op(GenObj_t05_arg0_8c7233 *arg, GenObj_t05_arg1_ebf497 *ctx_b)
{
  arg->f_4c = GenMulF(GT_LOAD_P(GenObj_t05_GenObjNest_000b15ec_1, ctx_b->f_0)->f_8, 0.5f);
  arg->f_50 = GenMulF(GT_LOAD_P(GenObj_t05_GenObjNest_000b15ec_1, ctx_b->f_0)->f_c, 0.9f);
  arg->f_54 = gt_fpu_from_bits(GT_LOAD_P(GenObj_t05_GenObjNest_000b15ec_1, ctx_b->f_0)->f_0_u32);
  arg->f_58 = GenMulF(GT_LOAD_P(GenObj_t05_GenObjNest_000b15ec_1, ctx_b->f_0)->f_8, 0.5f);
  arg->f_5c = GenMulF(GT_LOAD_P(GenObj_t05_GenObjNest_000b15ec_1, ctx_b->f_0)->f_c, 0.1f);
  arg->f_60 = gt_fpu_from_bits(GT_LOAD_P(GenObj_t05_GenObjNest_000b15ec_1, ctx_b->f_0)->f_4_u32);
  r2_fn_a_000b1534(arg, ctx_b);
  return;
}
