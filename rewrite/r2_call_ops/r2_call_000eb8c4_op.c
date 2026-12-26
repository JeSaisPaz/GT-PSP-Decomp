/* GT PSP EBOOT 0x000eb8c4 - adapted operation */
#include "r2_call_ops.h"

u32 r2_call_000eb8c4_op(void)
{
  s32 index;
  s32 index_b;
  index = r2_fn_000ecff8();
  index_b = r2_fn_000eced8();
  return ((index + index_b) + 0x18U) & 0xfffffff0;
}
