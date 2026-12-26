/* GT PSP EBOOT 0x0012c244 - adapted operation */
#include "r2_call_ops.h"

u64 r2_call_0012c244_op(u32 arg, u32 arg_b)
{
  u32 global;
  u32 outcome;
  global = r2_fn_b_001323fc();
  outcome = r2_fn_00132578(global, ((u64) (u32) (arg_b) << 32) | (u32) (arg));
  return r2_concat44(0x28u, outcome);
}
