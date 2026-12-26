/* GT PSP EBOOT 0x000db220 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_tail_000db220_op(GenObj_t13_arg0_8bb710 *arg)
{
  s32 index;
  s32 index_b;
  u32 slot;
  s32 status;
  u8 *start_p;
  u32 cnt;
  GenObj_t13_000db220_tmp5 *item;
  item = ((void *)( GT_LOAD_P(void, arg->f_660_ptr)));
  start_p = (u8 *) GT_LOAD_P(void, arg->f_65c_ptr);
  index_b = r2_fn_000d6a8c(arg);
  slot = 0;
  if (((s32) (__INTPTR_TYPE__) index_b) <= (((s32) (((u8 *) item) - start_p)) >> 4))
  {
    slot = 0;
    index = 0;
    index_b = 0;
    while (cnt = r2_fn_b_000d5f80(arg), ((s32) (__INTPTR_TYPE__) index) < ((s32) (__INTPTR_TYPE__) cnt))
    {
      item = (((void *)( GT_LOAD_P(void, arg->f_c0_ptr)))) + index_b;
      if (item->f_11 == '\0')
      {
        if (item->f_10 == '\0')
        {
          status = r2_fn_a_000e3f14(item);
          if ((status != (-1)) && ((item = r2_fn_000e484c(item, arg->f_65c + (status * 0x10), status, (((void *)( arg))) + 0x668), item != 0)))
          {
            slot = 1;
          }
        }
        index = index + 1;
        index_b = index_b + 0x2f8;
      }
      else
      {
        index = index + 1;
        r2_fn_000e4108((void *) item);
        index_b = index_b + 0x2f8;
      }
    }

  }
  return slot;
}
