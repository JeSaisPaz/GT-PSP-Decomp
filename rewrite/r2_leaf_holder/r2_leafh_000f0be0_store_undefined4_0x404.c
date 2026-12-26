/* GT PSP EBOOT 0x000f0be0 - adapted operation */
#include "r2_leaf_holder.h"
#pragma GCC diagnostic ignored "-Wcast-align"

void r2_leafh_000f0be0_store_undefined4_0x404(GenObj_mech_lh_arg0_1749d7 *ctx)
{
  GenObj_mech_lh_000f0be0_tmp *item;
  u32 status;
  GT_LOAD_P(GenObj_mech_lh_000f0be0_tmp, ctx->f_0)->f_404_u32 = 0;
  GT_LOAD_P(GenObj_mech_lh_000f0be0_tmp, ctx->f_0)->f_80c_u32 = 0;
  item = GT_LOAD_P(GenObj_mech_lh_000f0be0_tmp, ctx->f_0);
  if (item->f_824 != '\0')
  {
    status = item->f_404 + 1;
    if (status < 0x101)
    {
      *((u32 *)(void *)(((u8 *) item) + (item->f_404 * 4) + 4)) = 0x20001;
      item->f_404_u32 = status;
      item = GT_LOAD_P(GenObj_mech_lh_000f0be0_tmp, ctx->f_0);
    }
    status = item->f_80c + 1;
    if (status < 0x101)
    {
      *((u32 *)(void *)(((u8 *) item) + (item->f_80c * 4) + 0x40c)) = 0x20001;
      item->f_80c_u32 = status;
      GT_LOAD_P(GenObj_mech_lh_000f0be0_tmp, ctx->f_0)->f_824_u8 = 0;
    }
    else
    {
      item->f_824_u8 = 0;
    }
  }
  return;
}
