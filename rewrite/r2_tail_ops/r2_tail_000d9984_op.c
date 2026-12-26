/* GT PSP EBOOT 0x000d9984 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wsign-compare"

s32 r2_tail_000d9984_op(GenObj_t13_arg0_f9c7b1 *arg, s32 arg_b)
{
  u8 slot;
  s32 status;
  GenObj_t13_000d9984_tmp2 *item;
  s32 index;
  s32 index_b;
  if (arg->f_640 == 0)
  {
    return -1;
  }
  status = r2_fn_b_000d5f80(arg);
  index = 0;
  index_b = 0;
  do
  {
    while (1)
    {
      if (status <= index)
      {
        return -1;
      }
      item = GT_LOAD_P(void, *(((GT_PTR32(void) *)( ((((void *)( ((((void *)( GT_LOAD_P(GenObj_t13_000d9984_tmp2, arg->f_c0)))) + index_b)))) + 0x2e4)))));
      index_b = index_b + 0x2f8;
      if (item != 0)
        break;
      label_1:
      index = index + 1;

    }

    if (GT_LOAD_P(GenObj_t13_GenObjNest_000d9984_1, arg->f_130)->f_0 == ((u8) item->f_2))
    {
      slot = arg_b == 0;
      arg_b = arg_b - 1;
      if (slot)
      {
        return index;
      }
      goto label_1;
    }
    index = index + 1;
  }
  while (1);
}
