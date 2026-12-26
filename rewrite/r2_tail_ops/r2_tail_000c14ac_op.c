/* GT PSP EBOOT 0x000c14ac - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"

u32 r2_tail_000c14ac_op(u32 arg, u32 arg_b, s32 *ctx_c)
{
  s32 *ref;
  u32 slot;
  s32 index;
  ref = r2_fn_a_000c141c(arg, 4);
  if (ref == 0)
  {
    return 0;
  }
  if (ctx_c == 0)
  {
    return 0;
  }
  index = *ref;
  if (index < 6)
  {
    return 0;
  }
  if (((((void *)(((u8 *)(ref)) + (64))))) == 0)
  {
    return 0;
  }
  slot = 0;
  switch (arg_b)
  {
    case 0:
      index = 0;
      break;

    case 1:
      index = 1;
      break;

    case 2:
      index = 2;
      break;

    case 3:
      index = index - 3;
      goto label_1;

    case 4:
      index = index - 2;
      goto label_1;

    case 5:
      index = index - 1;
      label_1:
    if (index < 0)
    {
      return 0;
    }

      break;

    default:
      goto label_2;

  }

  slot = 1;
  *ctx_c = (((s32 *)( ((((u8 *)( ref))) + 0x40))))[(index * 0x10) + 5];
  label_2:
  return slot;

}
