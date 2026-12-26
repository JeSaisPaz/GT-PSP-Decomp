/* GT PSP EBOOT 0x000a6744 - adapted operation */
#include "r2_leaf_holder.h"

u8 *r2_leafh_000a6744_get_char_0x2dc(GenObj_mech_lh_arg0_9547ff *ctx)
{
  if (GT_LOAD_P(GenObj_mech_lh_GenObjNest_000a6744_1, ctx->f_0)->f_2dc_u8 == 0)
  {
    return 0;
  }
  return GT_LOAD_P(GenObj_mech_lh_GenObjNest_000a6744_1, ctx->f_0)->f_5c;
}
