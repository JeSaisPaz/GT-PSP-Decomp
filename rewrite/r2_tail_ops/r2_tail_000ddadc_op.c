/* GT PSP EBOOT 0x000ddadc - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000ddadc_op(GenObj_t11_arg0_602a0e *arg, s32 arg_b)
{
  u8 slot;
  s32 status;
  u8 slot_b;
  GenObj_t11_000ddadc_tmp2 *item;
  item = (((void *)( GT_LOAD_P(void, arg->f_c0_ptr)))) + (arg_b * 0x2f8);
  slot = 1;
  if ((item->f_c == 0) || (item->f_10 == '\0'))
  {
    slot = 0;
  }
  slot_b = !slot;
  if ((item->f_c == 0) || (item->f_4 != 1))
  {
    slot_b = slot_b | 2;
  }
  else
  {
    status = r2_fn_a_000e45e8(item);
    if (status == 0)
    {
      slot_b = slot_b | 2;
    }
  }
  status = r2_fn_a_000e45e8(item);
  if (status == 0)
  {
    slot_b = slot_b | 4;
  }
  if (item->f_1fc < (-1))
  {
    slot_b = slot_b | 8;
  }
  return (u8) (slot_b);
}
