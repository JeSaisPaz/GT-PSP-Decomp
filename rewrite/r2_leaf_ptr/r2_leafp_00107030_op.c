/* GT PSP EBOOT 0x00107030 - adapted operation */
#include "r2_leaf_ptr.h"

void r2_leafp_00107030_op(GenObj_mech_lp_arg0_9eba0d *ctx, u32 arg_b, u32 arg_c_word)
{
  u8 arg_c = (u8) arg_c_word;
  u32 slot;
  u32 *ref;
  slot = 1 << (arg_b & 0x1f);
  ref = GT_LOAD_P(void, ctx->f_0);
  if (arg_c == '\0')
  {
    *ref = (*ref) & (~slot);
    return;
  }
  *ref = (*ref) | slot;
  return;
}
