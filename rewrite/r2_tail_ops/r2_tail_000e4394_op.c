/* GT PSP EBOOT 0x000e4394 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000e4394_op(GenObj_t14_arg0_bcaa53 *arg, s32 *ctx_b)
{
  GenObj_t14_000e4394_ptr *item;
  s32 status;
  GenObj_t14_000e4394_ptr2 *item_b;
  s32 status_b;
  item_b = GT_LOAD_P(GenObj_t14_000e4394_ptr2, arg->f_2e4);
  if (item_b != 0)
  {
    status_b = arg->f_4;
    if (status_b == 3)
    {
      return 0;
    }
    if (item_b->f_0 == (-1))
    {
      return 0;
    }
    if (item_b->f_37 == '\0')
    {
      return 0;
    }
    item = r2_fn_000e3ea0(arg);
    if (item != 0)
    {
      if (item->f_5 == '\0')
      {
        return 0;
      }
      status = item->f_0;
      if (status != item_b->f_14)
      {
        return 0;
      }
      if (status_b == status)
      {
        return 0;
      }
      *ctx_b = status;
      if (status != 1)
      {
        return 1;
      }
      if ((((u32)( item->f_4))) == (((u32)( (((s32)( GT_LOAD_P(GenObj_t14_000e4394_ptr2, arg->f_2e4)->f_3f)))))))
      {
        return 1;
      }
    }
  }
  return 0;
}
