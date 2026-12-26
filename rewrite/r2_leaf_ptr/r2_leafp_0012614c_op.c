/* GT PSP EBOOT 0x0012614c - adapted operation */
#include "r2_leaf_ptr.h"

s32 *r2_leafp_0012614c_op(GenObj_mech_lp_arg0_5e4e02 *ctx, s32 arg_b)
{
  s32 *ref;
  s32 status;
  s32 *ref_b;
  s32 *ref_c;
  ref_b = GT_LOAD_P(void, ctx->f_0);
  if (ref_b == GT_LOAD_P(void, ctx->f_4))
  {
    return 0;
  }
  status = *ref_b;
  ref_c = ref_b + 7;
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
    ref_c = ref_c + 7;
    ref_b = ref;
    ref = ref + 7;
  }

  return 0;
}
