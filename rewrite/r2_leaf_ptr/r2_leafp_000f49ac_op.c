/* GT PSP EBOOT 0x000f49ac - adapted operation */
#include "r2_leaf_ptr.h"

void r2_leafp_000f49ac_op(GenObj_mech_lp_arg0_2ed06d *ctx)
{
  u32 *ref;
  s32 index;
  GenObj_mech_lp_000f49ac_ptr2 *item;
  s32 index_b;
  ctx->f_2c = 0;
  index_b = 0;
  item = ((void *)( ctx));
  do
  {
    index = 0;
    ref = ((void *)( ctx));
    do
    {
      ref = ref + 1;
      index = index + 1;
      *ref = 0;
    }
    while (index != 2);
    index_b = index_b + 1;
    item->f_24 = 0xff;
    ctx = (((void *)( ctx))) + 8;
    item->f_28 = 0xff;
    item = (GenObj_mech_lp_000f49ac_ptr2 *)(void *)(((u8 *) item) + 1);
  }
  while (index_b != 4);
  return;
}
