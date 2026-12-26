/* GT PSP EBOOT 0x000ef564 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000ef564_op(u32 arg, s32 arg_b, GenObj_t15_arg2_6910d8 *arg_c, GenObj_t15_arg3_9135bc *arg_d)
{
  u32 *cursor;
  u32 *cursor2;
  s32 status;
  s32 index;
  u32 slot;
  u32 slot_b;
  u32 slot_c;
  (void) arg;
  if (3 < arg_b)
  {
    cursor2 = ((void *)( ((((void *)( arg_c))) + (arg_b * 0xc))));
    status = (arg_b * 3) - 9;
    slot = cursor2[-1];
    slot_b = cursor2[-2];
    cursor = (((void *)( cursor2))) - 12;
    slot_c = cursor2[-3];
    if (0 < status)
    {
      index = 0;
      do
      {
        cursor = (((void *)( cursor))) - 4;
        cursor2 = (((void *)( cursor2))) - 4;
        index = index + 1;
        *cursor2 = *cursor;
      }
      while (index != status);
    }
    cursor = ((void *)( ((((void *)( arg_d))) + (arg_b * 8))));
    arg_c->f_20 = GenBitsF32(((u32)( slot)));
    status = (arg_b * 2) - 6;
    cursor2 = (((void *)( cursor))) - 8;
    arg_c->f_18 = GenBitsF32(((u32)( slot_c)));
    arg_c->f_1c = GenBitsF32(((u32)( slot_b)));
    slot = cursor[-1];
    slot_b = cursor[-2];
    if (0 < status)
    {
      index = 0;
      do
      {
        cursor2 = (((void *)( cursor2))) - 4;
        cursor = (((void *)( cursor))) - 4;
        index = index + 1;
        *cursor = *cursor2;
      }
      while (index != status);
    }
    arg_d->f_14 = GenBitsF32(((u32)( slot)));
    arg_d->f_10 = GenBitsF32(((u32)( slot_b)));
  }
  return;
}
