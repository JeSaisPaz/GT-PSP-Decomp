/* GT PSP EBOOT 0x000d6c34 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wsign-compare"

s64 r2_tail_000d6c34_op(GenObj_t11_arg0_373954 *arg)
{
  GenObj_t11_000d6c34_ptr *item;
  s32 index;
  u32 status;
  u32 index_b;
  u64 status_b;
  index = r2_fn_a_000d6a84(arg);
  if (index == 0)
  {
    status_b = r2_fn_000d5c70(arg);
    item = (((void *)( GT_LOAD_P(GenObj_t11_000d6c34_ptr, arg->f_130)))) + 0x38;
    index_b = item->f_0;
    index = GT_LOAD_P(GenObj_t11_000d6c34_ptr, arg->f_130)->f_3c;
    if ((index_b != 0) || (index != 0))
    {
      if (item->f_0_u64 <= status_b)
        goto label_1;
      status = index_b - (((s32)( status_b)));
      if (((index - (((s32)( (status_b >> 0x20))))) == (((u32)( (index_b < status))))) && (status < 0xea61))
      {
        return status;
      }
    }
    index_b = 60000;
  }
  else
  {
    label_1:
    index_b = 0;

  }
  return index_b;
}
