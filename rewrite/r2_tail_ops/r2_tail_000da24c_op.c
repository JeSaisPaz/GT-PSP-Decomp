/* GT PSP EBOOT 0x000da24c - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000da24c_op(GenObj_t15_arg0_e3d84b *arg, u32 arg_b_word, s32 arg_c)
{
  u8 arg_b = (u8) arg_b_word;
  u8 slot;
  u8 slot_b;
  s32 status;
  s32 status_b;
  u8 *ref;
  while (1)
  {
    slot = 0;
    if (arg->f_640 != 0)
    {
      status = r2_fn_000e012c(arg_b);
      if (status == 0)
      {
        return 0;
      }
      slot = 1;
      if (arg->f_640 == 0)
      {
        slot = 0;
        r2_fn_000e0160();
      }
    }
    ref = (((void *)( arg))) + 0xc8;
    if (arg_b == '\0')
    {
      status_b = r2_fn_0033053c(ref);
      if (status_b == 0)
      {
        if (slot)
        {
          r2_fn_000e0160();
          return 0;
        }
        return 0;
      }
    }
    else
    {
      r2_fn_a_003304e0(ref);
    }
    slot_b = 1;
    if (slot || ((slot_b = 0, arg->f_640 == 0)))
      break;
    r2_fn_b_0033057c(ref);
    if (arg_b == '\0')
    {
      return 0;
    }
  }

  arg->f_5b4 = slot_b;
  if (arg_c == 0)
  {
    return 1;
  }
  arg->f_640 = arg_c;
  return 1;
}
