/* GT PSP EBOOT 0x000ed098 - adapted operation */
#include "r2_leaf_ptr.h"

void r2_leafp_000ed098_op(s32 *ctx, s32 arg_b, s32 arg_c)
{
  s32 index;
  index = *ctx;
  *ctx = index + 1;
  ctx[(index * 2) + 2] = arg_c;
  ctx[(index * 2) + 1] = arg_b;
  return;
}
