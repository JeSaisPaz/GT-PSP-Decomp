/* GT PSP EBOOT 0x0012e450 - adapted operation */
#include "r2_leaf_ptr.h"

u32 *r2_leafp_0012e450_param(u32 *ctx, GenObj_mech_lp_arg1_b293d0 *ctx_b)
{
  u32 slot;
  u32 slot_b;
  u32 slot_c;
  GenObj_mech_lp_arg1_b293d0 *item;
  u32 *ref;
  ref = (((void *)( ctx_b))) + 0x180;
  item = ((void *)( ctx));
  do
  {
    slot = ctx_b->f_4;
    slot_b = ctx_b->f_8;
    slot_c = ctx_b->f_c;
    item->f_0 = ctx_b->f_0;
    ctx_b = (((void *)( ctx_b))) + 0x10;
    item->f_4 = slot;
    item->f_8 = slot_b;
    item->f_c = slot_c;
    item = (((void *)( item))) + 0x10;
  }
  while ((((void *)( ctx_b))) != ref);
  return ctx;
}
