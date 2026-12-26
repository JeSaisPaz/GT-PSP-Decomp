/* GT PSP EBOOT 0x000e5a6c - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000e5a6c_op(GenObj_t15_arg0_9ae06e *arg)
{
  s32 index;
  GenObj_t15_000e5a6c_tmp2 *item;
  s32 index_b;
  s32 index_c;
  s32 status;
  index_b = 0;
  index = r2_fn_a_000d0c9c((((void *)( arg))) + 4);
  if (index == 0)
  {
    for (; index = r2_fn_b_000d5f80(arg), index_b < index; index_b = index_b + 1)
    {
      index = r2_fn_b_000d72c8(arg, index_b);
      if (index != 0)
        goto label_1;
    }

  }
  else
  {
    index = r2_fn_b_000d5f80(arg);
    index = (index / 2) - 1;
    if (index < 0)
    {
      index = 0;
    }
    index_b = r2_fn_000d6170(arg, index);
    label_1:
    index = 0;

    if ((-1) < index_b)
    {
      index_c = 0;
      label_2:
      do
      {
        status = r2_fn_b_000d5f80(arg);
        if (status <= index)
          break;
        item = (((void *)( GT_LOAD_P(GenObj_t15_000e5a6c_tmp2, arg->f_c0)))) + index_c;
        index_c = index_c + 0x2f8;
        if (item->f_c != 0)
        {
          if (item->f_4 != 1)
          {
            index = index + 1;
            goto label_2;
          }
          status = r2_fn_c_000e45e8(item);
          if (status != 0)
          {
            r2_fn_000e5838(arg, index_b, index);
          }
        }
        index = index + 1;
      }
      while (1);

    }
  }
  return;
}
