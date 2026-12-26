/* GT PSP EBOOT 0x000cad68 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000cad68_op(GenObj_t10_arg0_46a8cf *arg)
{
  s32 index;
  arg->f_a8 = 0;
  index = 0;
  arg->f_ac = 0;
  arg->f_b4 = 0;
  arg->f_b8 = 0;
  arg->f_bc = 0;
  arg->f_c0 = 0;
  arg->f_c4 = 0;
  arg->f_b0 = 0;
  arg->f_cc = 0;
  arg->f_d0 = 0;
  arg->f_d4 = 0;
  arg->f_e0 = 0;
  arg->f_e4 = 0;
  arg->f_dc = 0;
  do
  {
    index = index + 1;
    arg->f_ec = 0;
    arg = (((void *)( arg))) + 4;
  }
  while (index != 10);
  return;
}
