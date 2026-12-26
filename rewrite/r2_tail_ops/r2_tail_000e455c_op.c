/* GT PSP EBOOT 0x000e455c - adapted operation */
#include "r2_tail_ops.h"

u64 r2_tail_000e455c_op(GenObj_t11_arg0_aa7ee0 *arg, u32 arg_b, u32 arg_c, s32 arg_d)
{
  u32 slot;
  s32 high;
  GenObj_t11_000e455c_tmp2 *item;
  s32 index;
  s32 index_b;
  (void) arg_b;
  item = GT_LOAD_P(GenObj_t11_000e455c_tmp2, arg->f_2e4);
  index = arg->f_2d8;
  index_b = arg->f_2dc;
  if ((item != 0) && (arg->f_1c == 1))
  {
    index = item->f_18;
    index_b = item->f_1c;
  }
  if ((index == (-1)) && (index_b == (-1)))
  {
    return 0xffffffffffffffffULL;
  }
  slot = arg_c - index;
  high = (arg_d - index_b) - ((s32)((arg_c < slot)));
  if (high < 0)
  {
    slot = 0;
    high = 0;
  }
  return ((((u64)( ((u32)( high))))) << 32) | (((u32)( slot)));

}
