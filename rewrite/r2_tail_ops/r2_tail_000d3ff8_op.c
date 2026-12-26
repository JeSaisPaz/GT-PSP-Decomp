/* GT PSP EBOOT 0x000d3ff8 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000d3ff8_op(GenObj_t09_arg0_602a0e *arg)
{
  u8 slot;
  GenObj_t09_000d3ff8_tmp *item;
  s32 index;
  s32 index_b;
  u32 cnt;
  index_b = 0;
  index = 0;
  do
  {
    cnt = r2_fn_b_000d5f80(arg);
    slot = ((s32) (__INTPTR_TYPE__) cnt) <= ((s32) (__INTPTR_TYPE__) index_b);
    index_b = index_b + 1;
    if (slot)
    {
      return (u8) (1);
    }
    item = (((void *)( GT_LOAD_P(void, arg->f_c0_ptr)))) + index;
    index = index + 0x2f8;
  }
  while ((item->f_c == 0) || (((u8) item->f_10) != '\0'));
  return (u8) (0);
}
