/* GT PSP EBOOT 0x000d05d8 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000d05d8_op(GenObj_t08_arg0_9c5504 *arg, void *object2)
{
  s32 slot;
  if (arg->f_79 < '\x03')
  {
    slot = ((s32)( arg->f_79));
  }
  else
  {
    arg->f_79 = 0;
    slot = 0;
  }
  r2_fn_a_00305298((((void *)( arg))) + (slot * 0x28), object2);
  arg->f_79 = arg->f_79 + '\x01';
  if (arg->f_78 < '\x03')
  {
    arg->f_78 = arg->f_78 + '\x01';
  }
  return;
}
