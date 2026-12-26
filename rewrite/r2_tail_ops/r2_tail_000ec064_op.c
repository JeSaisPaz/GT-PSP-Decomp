/* GT PSP EBOOT 0x000ec064 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000ec064_op(GenObj_tailfin_arg0_e3618a *arg, u32 arg_b)
{
  GenFrame_000ec064 frame;
  u32 outcome;
  u32 status;
  u32 index;
  GenObj_tailfin_000ec064_tmp4 *item;
  frame.f_7c = arg_b;
  r2_fn_a_003b4b40(&frame.f_7c, (((void *)( arg))) + 0xc8);
  outcome = r2_fn_a_003b4b40(&frame.f_7c, &arg->f_c9);
  r2_fn_003b4b40(outcome, (((void *)( arg))) + 0xca);
  arg->f_b7 = arg->f_c9;
  r2_fn_a_003b4b98(&frame.f_7c, (((void *)( arg))) + 0xcb);
  r2_fn_003b4b6c(&frame.f_7c, &frame.f_78);
  if (frame.f_78 != 0)
  {
    index = 0;
    item = 0;
    do
    {
      if (index < (((u32)( GT_LOAD_P(GenObj_tailfin_000ec064_tmp4, arg->f_cc)->f_4))))
      {
        r2_fn_000ed278((((void *)( item))) + GT_LOAD_P(GenObj_tailfin_000ec064_tmp4, arg->f_cc)->f_0, &frame.f_7c);
      }
      else
      {
        r2_fn_000ed310(frame.f_74, &frame.f_7c);
        r2_fn_a_000ed278(frame.f_74, &frame.f_7c);
      }
      index = index + 1;
      item = (((void *)( item))) + 0x54;
    }
    while (index < frame.f_78);
    index = 0;
    if (frame.f_78 != 0)
    {
      item = GT_LOAD_P(GenObj_tailfin_000ec064_tmp4, arg->f_cc);
      while (1)
      {
        if (index < item->f_c)
        {
          r2_fn_000ecfac(item->f_8 + (index * 8), &frame.f_7c);
        }
        else
        {
          r2_fn_000ecef4(frame.f_74, &frame.f_7c);
          r2_fn_a_000ecfac(frame.f_74, &frame.f_7c);
        }
        index = index + 1;
        if (frame.f_78 <= index)
          break;
        item = GT_LOAD_P(GenObj_tailfin_000ec064_tmp4, arg->f_cc);
      }

      index = 0;
      if (frame.f_78 != 0)
      {
        status = arg->f_d8;
        while (1)
        {
          if (index < status)
          {
            r2_fn_003b4b98(&frame.f_7c, arg->f_d4 + index);
            r2_fn_000ebc00(arg, index);
          }
          else
          {
            r2_fn_a_003b4b98(&frame.f_7c, frame.f_80);
          }
          index = index + 1;
          if (frame.f_78 <= index)
            break;
          status = arg->f_d8;
        }

      }
    }
  }
  return;
}
