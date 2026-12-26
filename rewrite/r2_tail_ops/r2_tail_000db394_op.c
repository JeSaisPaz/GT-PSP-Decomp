/* GT PSP EBOOT 0x000db394 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000db394_op(GenObj_t04_arg0_f8a9bb *arg)
{
  s32 status;
  status = r2_fn_a_000d5e58(arg);
  if ((status != 0) && (arg->f_5b8 == '\0'))
  {
    arg->f_25 = 0;
  }
  return;
}
