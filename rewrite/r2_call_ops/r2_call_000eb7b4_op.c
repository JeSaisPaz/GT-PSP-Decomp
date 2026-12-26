/* GT PSP EBOOT 0x000eb7b4 - adapted operation */
#include "r2_call_ops.h"

u32 r2_call_000eb7b4_op(void)
{
  u32 outcome;
  outcome = r2_fn_0035e344(0xec);
  r2_fn_000ecd34(outcome, 1);
  return outcome;
}
