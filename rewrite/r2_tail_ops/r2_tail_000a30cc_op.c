/* GT PSP EBOOT 0x000a30cc - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a30cc_op(GenObj_tail_arg0_2e0228 *arg)
{
  GenObj_tail_000a30cc_tmp *item;
  s32 index;
  index = 0;
  item = ((void *)( (&arg->f_30)));
  arg->f_4 = 0x65000000;
  arg->f_8 = 0;
  arg->f_9 = 0;
  arg->f_a = 0;
  arg->f_b = 0;
  do
  {
    index = index + 1;
    r2_fn_0012e2cc(&item->f_8);
    item->f_8 = 0xffffffff;
    item->f_c = 0xffffffff;
    item = (((void *)( item))) + 0x180;
  }
  while (index != 3);
  r2_fn_001542f8((((void *)( arg))) + 0xc);
  arg->f_4be = 0;
  arg->f_2d = 0xff;
  arg->f_30 = 0;
  arg->f_2c = 0;
  arg->f_2e = 0;
  arg->f_2f = 0;
  arg->f_4b8 = 0;
  arg->f_4ba = 0;
  arg->f_4bc = 0;
  return;
}
