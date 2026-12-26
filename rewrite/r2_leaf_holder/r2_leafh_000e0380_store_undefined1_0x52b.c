/* GT PSP EBOOT 0x000e0380 - adapted operation */
#include "r2_leaf_holder.h"

void r2_leafh_000e0380_store_undefined1_0x52b(GenObj_mech_lh_arg0_4f2ae1 *ctx)
{
  GenObj_mech_lh_000e0380_tmp *item;
  s32 index;
  index = 0;
  do
  {
    item = (GenObj_mech_lh_000e0380_tmp *)(void *)(((u8 *) GT_LOAD_P(GenObj_mech_lh_000e0380_tmp, ctx->f_0)) + (index * 4));
    index = index + 1;
    item->f_4ac = 0;
  }
  while (index != 4);
  GT_LOAD_P(GenObj_mech_lh_000e0380_tmp, ctx->f_0)->f_52b_u8 = 0;
  return;
}
