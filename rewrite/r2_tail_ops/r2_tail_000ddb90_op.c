/* GT PSP EBOOT 0x000ddb90 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000ddb90_op(GenObj_t11_arg0_602a0e *arg, s32 arg_b)
{
  u32 slot;
  GenObj_t11_000ddb90_tmp2 *item;
  item = (((void *)( GT_LOAD_P(void, arg->f_c0_ptr)))) + (arg_b * 0x2f8);
  if (item->f_1fc < (-1))
  {
    slot = 0;
    if (item->f_14 != '\0')
    {
      if (((u8) item->f_15) == '\0')
      {
        slot = 0;
      }
      else
      {
        slot = 1;
      }
    }
  }
  else
  {
    item = r2_fn_000ddadc(arg, arg_b);
    slot = 0;
    if (item == 0)
    {
      slot = 1;
    }
  }
  return slot;
}
