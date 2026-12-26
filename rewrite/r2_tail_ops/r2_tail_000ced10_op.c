/* GT PSP EBOOT 0x000ced10 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC optimize ("O1")

u32 r2_tail_000ced10_op(u32 *ctx, u32 value2, u32 value3)
{
  return r2_fn_000d756c(*ctx, value2, value3);
}
