/* GT PSP EBOOT 0x000a76c4 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a76c4_op(GenObj_t02_arg0_bd7905 *arg, u32 arg_b, u32 arg_c, u32 arg_d)
{
  GenFrame_000a76c4 frame;
  GenObj_t02_000a76c4_tmp *item;
  s32 index;
  float fvalue;
  frame.f_30 = arg->f_7c;
  frame.f_24 = arg->f_80;
  index = 8;
  fvalue = arg->f_7c;
  item = (((void *)( arg))) + 0x64;
  frame.f_2c = frame.f_24;
  frame.f_28 = frame.f_30;
  while (1)
  {
    index = index - 1;
    if (fvalue < frame.f_30)
    {
      frame.f_30 = fvalue;
    }
    if (frame.f_28 < fvalue)
    {
      frame.f_28 = fvalue;
    }
    fvalue = item->f_1c;
    if (fvalue < frame.f_24)
    {
      frame.f_24 = fvalue;
    }
    if (frame.f_2c < fvalue)
    {
      frame.f_2c = fvalue;
    }
    if (index == 0)
      break;
    fvalue = item->f_5c;
    item = (((void *)( item))) + 0x44;
  }

  frame.f_2c = GenNegF(frame.f_2c);
  frame.f_24 = GenNegF(frame.f_24);
  frame.f_18 = arg->f_10;
  frame.f_20 = arg_c;
  frame.f_1c = arg_d;
  frame.f_14 = arg_b;
  r2_fn_000a75d0(&frame.f_30, r2_fn_000a81d4, arg);
  return;
}
