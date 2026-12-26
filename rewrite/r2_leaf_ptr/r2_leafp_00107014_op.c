/* GT PSP EBOOT 0x00107014 - adapted operation */
#include "r2_leaf_ptr.h"

u32 r2_leafp_00107014_op(GenObj_mech_lp_arg0_e8bfee *ctx, u32 arg_b)
{
  return (u8) ((GT_LOAD_P(GenObj_mech_lp_GenObjNest_00107014_1, ctx->f_0)->f_0 & (1 << (arg_b & 0x1f))) != 0);
}
