/* GT PSP EBOOT 0x000d5bbc - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000d5bbc_op(GenObj_t08_arg0_e3d84b *arg, u32 arg_b_word, u32 arg_c_word)
{
  u8 arg_b = (u8) arg_b_word;
  u8 arg_c = (u8) arg_c_word;
  s32 status;
  status = arg->f_640;
  arg->f_5b4 = 0;
  if (arg_b != '\0')
  {
    arg->f_640_u32 = 0;
  }
  r2_fn_b_0033057c((((void *)( arg))) + 0xc8);
  if ((status == 0) || (arg_c != '\0'))
  {
    return;
  }
  r2_fn_000e0160();
  return;
}
