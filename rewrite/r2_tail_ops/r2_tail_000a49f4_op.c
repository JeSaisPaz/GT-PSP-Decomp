/* GT PSP EBOOT 0x000a49f4 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a49f4_op(GenObj_t02_arg0_d76d96 *arg, u32 arg_b)
{
  GenFrame_000a49f4 frame;
  GenObj_t02_000a49f4_tmp *item;
  GenObj_t02_000a49f4_tmp *item_b;
  float fvalue;
  item = ((void *)( GT_LOAD_P(void, arg->f_4_ptr)));
  frame.f_54 = item->f_28;
  item_b = ((void *)( GT_LOAD_P(void, arg->f_8_ptr)));
  frame.f_50 = item->f_2c;
  fvalue = arg->f_10;
  frame.f_4c = item->f_30;
  frame.f_30[0] = arg_b;
  r2_fn_003465e8(arg->f_c, &frame.f_54);
  frame.f_60 = item_b->f_28;
  frame.f_5c = item_b->f_2c;
  frame.f_58 = item_b->f_30;
  r2_fn_003465e8(fvalue, &frame.f_60);
  frame.f_48 = frame.f_54;
  frame.f_44 = frame.f_50;
  frame.f_40 = frame.f_4c;
  r2_fn_00346a34(&frame.f_48, &frame.f_48, &frame.f_60);
  r2_fn_003a9adc(frame.f_30, &frame.f_48);
  return;
}
