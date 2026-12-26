/* GT PSP EBOOT 0x000e08e8 - adapted operation */
#include "r2_leaf_ptr.h"

u64 r2_leafp_000e08e8_op(GenObj_mech_lp_arg0_b34e4a *ctx)
{
  GenObj_mech_lp_000e08e8_tmp *item = GT_LOAD_P(GenObj_mech_lp_000e08e8_tmp, ctx->f_0);
  if (item->f_200 == 0)
  {
    return 0;
  }
  return item->f_208_u64;
}
