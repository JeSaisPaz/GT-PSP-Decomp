/* GT PSP EBOOT 0x000fa518 - adapted operation */
#include "r2_leaf_ptr.h"

GenObj_mech_lp_000fa518_tmp *r2_leafp_000fa518_op(GenObj_mech_lp_arg0_60d208 *ctx)
{
  GenObj_mech_lp_000fa518_tmp *item;
  item = GT_LOAD_P(GenObj_mech_lp_000fa518_tmp, ctx->f_0);
  if (item->f_20 == 0)
  {
    item = 0;
  }
  return item;
}
