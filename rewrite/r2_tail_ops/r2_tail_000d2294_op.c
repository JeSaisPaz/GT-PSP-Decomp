/* GT PSP EBOOT 0x000d2294 - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000d2294_op(u32 arg, s32 arg_b)
{
  u16 slot;
  u16 *ref;
  s32 index;
  (void) arg;
  ref = r2_fn_000d0d88(arg);
  if (ref != 0)
  {
    index = 0;
    slot = *ref;
    while (ref = (((void *)( ref))) + 2, arg_b != ((((s32)( (((((u32)( slot))) << 0x18) | ((((u32)( (slot >> 8)))) << 0x10))))) >> 0x10))
    {
      index = index + 1;
      if (index == 4)
      {
        arg_b = -1;
        goto label_1;
      }
      slot = *ref;
    }

    arg_b = index;
  }
  label_1:
  return arg_b;

}
