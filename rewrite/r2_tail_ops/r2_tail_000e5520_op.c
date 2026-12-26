/* GT PSP EBOOT 0x000e5520 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000e5520_op(GenObj_t13_arg0_38f144 *arg, u32 arg_b)
{
  u16 slot;
  u16 *cursor;
  s32 status;
  s32 index;
  u16 *cursor2;
  s32 index_b;
  s32 index_c;
  index_c = 1;
  while (1)
  {
    index = r2_fn_b_000d5f80(arg);
    index_b = index_c << 1;
    if (index <= index_c)
      break;
    index = 0;
    if (index_c < 1)
    {
      index_c = index_c + 1;
    }
    else
    {
      do
      {
        cursor = (((void *)( GT_LOAD_P(void, arg->f_138_ptr)))) + index_b;
        index = index + 1;
        status = r2_fn_000e5258(gt_ptr_from_u32(arg->f_c0 + ((((u32)( (*cursor)))) * 0x2f8)), arg_b,gt_ptr_from_u32(arg->f_c0 + ((((u32)( cursor[-1]))) * 0x2f8)));
        if (status != 0)
        {
          cursor2 = (((void *)( GT_LOAD_P(void, arg->f_138_ptr)))) + index_b;
          slot = *cursor2;
          *cursor2 = cursor2[-1];
          *(((u16 *)( ((((void *)( ((((void *)( GT_LOAD_P(void, arg->f_138_ptr)))) + index_b)))) - 2)))) = slot;
        }
        index_b = index_b - 2;
      }
      while (index_c != index);
      index_c = index_c + 1;
    }
  }

  return;
}
