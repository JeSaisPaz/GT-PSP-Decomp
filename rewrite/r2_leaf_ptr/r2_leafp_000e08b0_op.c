/* GT PSP EBOOT 0x000e08b0 - adapted operation */
#include "r2_leaf_ptr.h"

u32 r2_leafp_000e08b0_op(GenObj_mech_lp_arg0_ac7123 *ctx, GenObj_mech_lp_arg1_cd63f9 *ctx_b)
{
  u8 slot;
  u32 slot_b;
  GenObj_mech_lp_000e08b0_tmp2 *item;
  item = GT_LOAD_P(GenObj_mech_lp_000e08b0_tmp2, ctx->f_0);
  slot = item->f_52c != '\0';
  if (slot)
  {
    slot_b = item->f_504;
    ctx_b->f_0 = item->f_500;
    ctx_b->f_4 = slot_b;
  }
  return (u8) (slot);
}
