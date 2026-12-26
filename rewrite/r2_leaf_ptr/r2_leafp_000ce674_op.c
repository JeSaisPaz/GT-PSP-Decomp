/* GT PSP EBOOT 0x000ce674 - adapted operation */
#include "r2_leaf_ptr.h"

void r2_leafp_000ce674_op(GenObj_mech_lp_arg0_ae87f1 *arg, u32 *ctx_b)
{
  u32 slot;
  s32 index;
  u32 *ref;
  ref = &arg->f_23c;
  index = 0;
  do
  {
    slot = *ref;
    index = index + 1;
    ref = ref + 3;
    *ctx_b = slot;
    ctx_b = ctx_b + 1;
  }
  while (index != 0x10);
  return;
}
