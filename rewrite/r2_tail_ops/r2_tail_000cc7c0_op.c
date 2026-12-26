/* GT PSP EBOOT 0x000cc7c0 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000cc7c0_op(GenObj_t06_arg0_447a39 *arg)
{
  s32 index;
  arg->f_7c = 0x481907ff;
  index = 0;
  do
  {
    index = index + 1;
    arg->f_80 = 0x481907ff;
    arg->f_144 = 0x481907ff;
    arg = (((void *)( arg))) + 4;
  }
  while (index != 0x10);
  return;
}
