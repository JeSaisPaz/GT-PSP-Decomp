/* GT PSP EBOOT 0x000e0bc8 - adapted operation */
#include "r2_leaf_holder.h"

void r2_leafh_000e0bc8_store_undefined4_0x51c(GenObj_mech_lh_arg0_1c3af1 *ctx, s32 arg_b)
{
  u32 slot;
  GenObj_mech_lh_000e0bc8_tmp2 *item;
  item = (GenObj_mech_lh_000e0bc8_tmp2 *)(void *)(((u8 *) GT_LOAD_P(GenObj_mech_lh_000e0bc8_tmp2, ctx->f_0)) + ((arg_b * 0x90)));
  if (0 < item->f_21a)
  {
    item->f_2a0 = 1;
    slot = GT_LOAD_P(GenObj_mech_lh_000e0bc8_tmp2, ctx->f_0)->f_51c;
    item->f_2a1 = 0;
    item->f_29c = slot;
  }
  return;
}
