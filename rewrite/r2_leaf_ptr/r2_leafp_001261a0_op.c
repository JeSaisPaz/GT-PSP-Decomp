/* GT PSP EBOOT 0x001261a0 - adapted operation */
#include "r2_leaf_ptr.h"

u16 *r2_leafp_001261a0_op(GenObj_mech_lp_arg0_5e4e02 *ctx, u32 arg_b)
{
  u16 status;
  u16 *ref;
  u16 *ref_b;
  u16 *ref_c;
  ref_b = GT_LOAD_P(void, ctx->f_0);
  if (ref_b == GT_LOAD_P(void, ctx->f_4))
  {
    return 0;
  }
  status = *ref_b;
  ref_c = ref_b + 8;
  ref = ref_c;
  while (1)
  {
    if (arg_b == status)
    {
      return ref_b;
    }
    if (GT_LOAD_P(void, ctx->f_4) == ref)
      break;
    status = *ref_c;
    ref_c = ref_c + 8;
    ref_b = ref;
    ref = ref + 8;
  }

  return 0;
}
