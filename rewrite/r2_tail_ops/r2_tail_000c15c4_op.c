/* GT PSP EBOOT 0x000c15c4 - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000c15c4_op(u32 arg)
{
  s32 *ref;
  s32 slot;
  ref = r2_fn_a_000c141c(arg, 4);
  if (ref == 0)
  {
    slot = 0;
  }
  else
  {
    slot = (*ref) - 6;
    if ((*ref) < 7)
    {
      slot = 0;
    }
  }
  return slot;
}
