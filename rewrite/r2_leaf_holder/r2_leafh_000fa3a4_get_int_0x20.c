/* GT PSP EBOOT 0x000fa3a4 - adapted operation */
#include "r2_leaf_holder.h"

u32 r2_leafh_000fa3a4_get_int_0x20(GenObj_mech_lh_arg0_5001b3 *ctx)
{
  GenObj_mech_lh_000fa3a4_tmp *item;
  item = 0;
  if (GT_LOAD_P(GenObj_mech_lh_GenObjNest_000fa3a4_2, GT_LOAD_P(GenObj_mech_lh_000fa3a4_tmp, ctx->f_0)->f_20) != 0)
  {
    item = GT_LOAD_P(void, GT_LOAD_P(GenObj_mech_lh_GenObjNest_000fa3a4_2, GT_LOAD_P(GenObj_mech_lh_000fa3a4_tmp, ctx->f_0)->f_20)->f_48_ptr);
  }
  return item->f_68;
}
