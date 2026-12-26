/* GT PSP EBOOT 0x000d1018 - adapted operation */
#include "r2_leaf_ptr.h"

u32 r2_leafp_000d1018_op(GenObj_mech_lp_arg0_717309 *ctx)
{
  u32 slot;
  slot = GT_LOAD_P(GenObj_mech_lp_GenObjNest_000d1018_1, ctx->f_0)->f_0;
  return (((slot << 0x18) | (((slot >> 8) & 0xff) << 0x10)) | (((slot >> 0x10) & 0xff) << 8)) | (slot >> 0x18);
}
