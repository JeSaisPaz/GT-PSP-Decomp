/* GT PSP EBOOT 0x000a4710 - adapted operation */
#include "r2_tail_ops.h"
#include "../include/gt_fpu.h"

u32 r2_tail_000a4710_op(GenObj_tailfin_arg0_d76d96 *arg, float *ctx_b)
{
  GenFrame_000a4710 frame;
  GenObj_tailfin_000a4710_tmp *item;
  GenObj_tailfin_000a4710_tmp *item_b;
  float fvalue;
  item = ((void *)( GT_LOAD_P(void, arg->f_4_ptr)));
  frame.f_50 = item->f_34;
  item_b = ((void *)( GT_LOAD_P(void, arg->f_8_ptr)));
  frame.f_4c = item->f_38;
  fvalue = arg->f_10;
  frame.f_48 = item->f_3c;
  frame.f_44 = item->f_40;
  GT_STORE_P(frame.f_30[0] , ((float *)( ctx_b)));
  r2_fn_a_003466a0(arg->f_c, &frame.f_50);
  frame.f_60 = item_b->f_34;
  frame.f_5c = item_b->f_38;
  frame.f_58 = item_b->f_3c;
  frame.f_54 = item_b->f_40;
  r2_fn_a_003466a0(fvalue, &frame.f_60);
  frame.f_40 = frame.f_50;
  frame.f_3c = frame.f_4c;
  frame.f_38 = frame.f_48;
  frame.f_34 = frame.f_44;
  r2_fn_a_00346890(&frame.f_40, &frame.f_40, &frame.f_60);
  r2_fn_003a9aa8(frame.f_30, &frame.f_40);
  if ((((GT_LOAD_P(float, frame.f_30[0])[0] != 0.0f) || (GT_LOAD_P(float, frame.f_30[0])[1] != 0.0f)) || ((fvalue = GenBitsF32(((u32)( 0))), GT_LOAD_P(float, frame.f_30[0])[2] != 0.0f))) || (GT_LOAD_P(float, frame.f_30[0])[3] != 0.0f))
  {
    fvalue = GenBitsF32(((u32)( 1)));
  }
  return gt_fpu_bits(fvalue);
}
