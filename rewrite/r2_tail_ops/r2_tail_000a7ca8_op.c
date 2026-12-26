/* GT PSP EBOOT 0x000a7ca8 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a7ca8_op(GenObj_t02_arg0_555f78 *arg, GenObj_t02_arg1_c24176 *ctx_b)
{
  GenObj_t02_000a7ca8_tmp *item;
  s32 index;
  float fvalue;
  float fvalue2;
  arg->f_18 = GenBitsF32(((u32)( 0x3f800000)));
  arg->f_4 = 0;
  fvalue = ctx_b->f_0;
  arg->f_c = ctx_b->f_4;
  arg->f_8 = fvalue;
  arg->f_10 = ctx_b->f_8;
  arg->f_14 = ctx_b->f_20;
  fvalue2 = ctx_b->f_c;
  arg->f_40 = ctx_b->f_10;
  arg->f_3c = fvalue2;
  arg->f_44 = ctx_b->f_14;
  arg->f_48 = ctx_b->f_2c;
  arg->f_434 = ctx_b->f_38;
  if (arg->f_438 == '\0')
  {
    r2_fn_000a7798(arg, &arg->f_4, 1);
    arg->f_438 = 1;
    arg->f_43f = 0;
  }
  else
  {
    index = 0;
    item = (((void *)( arg))) + 0x70;
    do
    {
      index = index + 1;
      item->f_4 = item->f_c;
      item->f_8 = item->f_10;
      item = (((void *)( item))) + 0x44;
    }
    while (index != 8);
    arg->f_43f = 0;
  }
  arg->f_43c = 0;
  arg->f_43d = 0;
  arg->f_439 = 0;
  return;
}
