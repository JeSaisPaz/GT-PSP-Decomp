/* GT PSP EBOOT 0x000d9870 - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000d9870_op(GenObj_t10_arg0_602a0e *arg)
{
  u8 slot;
  s32 status;
  GenObj_t10_000d9870_tmp2 *item;
  s32 index;
  s32 index_b;
  s32 index_c;
  status = r2_fn_b_000d5f80(arg);
  index_c = 0;
  index = 0;
  index_b = 0;
  while (slot = index < status, index = index + 1, slot)
  {
    item = (((void *)( GT_LOAD_P(void, arg->f_c0_ptr)))) + index_b;
    index_b = index_b + 0x2f8;
    if (item->f_4 == 1)
    {
      index_c = index_c + (((u32)( ((-2) < item->f_1fc))));
    }
  }

  return index_c;
}
