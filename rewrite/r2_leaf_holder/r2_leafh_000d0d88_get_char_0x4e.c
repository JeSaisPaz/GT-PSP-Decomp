/* GT PSP EBOOT 0x000d0d88 - adapted operation */
#include "r2_leaf_holder.h"
#pragma GCC diagnostic ignored "-Wunused-variable"

GenObj_mech_lh_GenObjNest_000d0d88_1 *r2_leafh_000d0d88_get_char_0x4e(GenObj_mech_lh_arg0_aa0ca0 *ctx)
{
  s32 slot;
  GenObj_mech_lh_GenObjNest_000d0d88_1 *ref;
  ref = (GenObj_mech_lh_GenObjNest_000d0d88_1 *)(void *)(((u8 *) GT_LOAD_P(GenObj_mech_lh_GenObjNest_000d0d88_1, ctx->f_0)) + 64);
  if (GT_LOAD_P(GenObj_mech_lh_GenObjNest_000d0d88_1, ctx->f_0)->f_4e == '\0')
  {
    ref = 0;
  }
  return ref;
}
