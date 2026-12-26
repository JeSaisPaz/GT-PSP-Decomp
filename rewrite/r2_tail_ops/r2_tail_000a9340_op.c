/* GT PSP EBOOT 0x000a9340 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a9340_op(GenObj_tailfin_arg0_18d811 *arg)
{
  GenFrame_000a9340 frame;
  GenObj_tailfin_000a9340_tmp *item;
  u32 *ref;
  float fvalue;
  float fvalue2;
  float fvalue3;
  ref = ((void *)( (&arg->f_3e0)));
  fvalue3 = 1.0f;
  fvalue2 = 0.0f;
  frame.f_48 = GT_LOAD_P(GenObj_tailfin_GenObjNest_000a9340_1, arg->f_3ec)->f_0_u32;
  frame.f_44 = GenNegF(GT_LOAD_P(GenObj_tailfin_GenObjNest_000a9340_1, arg->f_3ec)->f_8);
  item = (((GenObj_tailfin_000a9340_tmp *)(void *)(((u8 *)((((void *)( arg))) + (arg->f_3e8 * 0x44))) + (0x70))));
  frame.f_40 = item->f_4;
  frame.f_3c = item->f_8;
  frame.f_38 = frame.f_40;
  frame.f_34 = frame.f_3c;
  r2_fn_b_00346c30(&frame.f_38, &frame.f_38, &frame.f_48);
  fvalue = (float) r2_fn_00346bec(&frame.f_38, ref);
  if (fvalue2 < fvalue)
  {
    fvalue = (float) r2_fn_00346708(ref);
    if (fvalue != fvalue2)
    {
      fvalue3 = (float) r2_fn_00346bcc(&frame.f_38, ref);
      fvalue3 = GenDivF(fvalue3, fvalue);
    }
    frame.f_58 = frame.f_48;
    frame.f_54 = frame.f_44;
    r2_fn_b_00346c30(&frame.f_58, &frame.f_58, &frame.f_40);
    frame.f_5c = arg->f_3e4;
    frame.f_60 = *ref;
    r2_fn_a_00346560(fvalue3, &frame.f_60);
    frame.f_50 = frame.f_58;
    frame.f_4c = frame.f_54;
    r2_fn_c_00346c0c(&frame.f_50, &frame.f_50, &frame.f_60);
    frame.f_30 = frame.f_50;
    frame.f_2c = frame.f_4c;
    r2_fn_c_00346c0c((((void *)( arg))) + 8, (((void *)( arg))) + 8, &frame.f_30);
    r2_fn_000a7798(arg, (((void *)( arg))) + 4, 1);
  }
  return;
}
