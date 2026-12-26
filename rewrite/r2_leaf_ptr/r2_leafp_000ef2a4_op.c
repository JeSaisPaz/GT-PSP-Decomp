/* GT PSP EBOOT 0x000ef2a4 - adapted operation */
#include "r2_leaf_ptr.h"

void r2_leafp_000ef2a4_op(GenObj_mech_lp_arg0_e4c905 *arg, GenObj_mech_lp_arg2_c76783 *ctx_b, GenObj_mech_lp_arg2_c76783 *ctx_c)
{
  GenObj_mech_lp_000ef2a4_fval *item;
  float fvalue;
  item = ((void *)( GT_LOAD_P(void, arg->f_1ac_ptr)));
  fvalue = GenDivF(GenNegF(item->f_c), GenAddF(GenAddF(GenMulF(ctx_c->f_0, item->f_0), GenMulF(ctx_c->f_4, item->f_4)), GenMulF(ctx_c->f_8, item->f_8)));
  ctx_b->f_0 = GenMulF(ctx_c->f_0, fvalue);
  ctx_b->f_4 = GenMulF(fvalue, ctx_c->f_4);
  ctx_b->f_8 = GenMulF(fvalue, ctx_c->f_8);
  return;
}
