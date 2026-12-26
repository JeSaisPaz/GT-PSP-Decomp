/* GT PSP EBOOT 0x0010d290 - adapted operation */
#include "r2_leaf_ptr.h"

float r2_leafp_0010d290_op(GenObj_mech_lp_arg0_3ee394 *ctx)
{
  GenObj_mech_lp_0010d290_tmp *item;
  float fvalue;
  item = GT_LOAD_P(GenObj_mech_lp_0010d290_tmp, ctx->f_0);
  fvalue = 4.0f;
  if (item->f_2c == '\0')
  {
    fvalue = 1.0f;
  }
  return GenAddF(GenMulF(item->f_114, item->f_114), GenMulF(fvalue, GenMulF(item->f_118, item->f_118)));
}
