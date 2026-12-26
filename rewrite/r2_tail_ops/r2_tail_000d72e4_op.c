/* GT PSP EBOOT 0x000d72e4 - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000d72e4_op(u32 arg)
{
  s32 status;
  s32 index;
  index = 0;
  while (1)
  {
    status = r2_fn_000d5f80(arg);
    if (status <= index)
    {
      return -1;
    }
    status = r2_fn_000d72c8(arg, index);
    if (status != 0)
      break;
    index = index + 1;
  }

  return index;
}
