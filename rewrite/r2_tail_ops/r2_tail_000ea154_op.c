/* GT PSP EBOOT 0x000ea154 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000ea154_op(GenObj_t09_arg0_b39dec *arg, u32 arg_b_word)
{
  u16 arg_b = (u16) arg_b_word;
  u32 status;
  GenObj_t09_000ea154_tmp2 *item;
  if (arg->f_11c == 0)
  {
    return;
  }
  r2_fn_a_003304e0((((void *)( arg))) + 0xc4);
  item = ((void *)( GT_LOAD_P(void, arg->f_11c_ptr)));
  if (item->f_1a == '\0')
  {
    status = (item->f_19_u8 + 1) & 3;
    if (status != item->f_18)
    {
      *(((u16 *)( ((((void *)( ((((void *)( item))) + ((((u32)( item->f_19_u8))) * 2))))) + 0x10)))) = arg_b;
      item->f_19 = ((s8)( status));
    }
  }
  r2_fn_b_0033057c((((void *)( arg))) + 0xc4);
  return;
}
