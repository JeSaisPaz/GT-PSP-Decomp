/* GT PSP EBOOT 0x00062cd0 - leaf helper */
#include "gen_sg2_c2.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void gen_sg2_c2_00062cd0(float value_float, GenObj_sg2_c2_arg1_0bc5aa *value2)
{
  u32 value = gt_fpu_bits(value_float);
  GenFrame_00062cd0 frame;
  s32 offset;
  float fvalue;
  if (GT_LOAD_P(GenObj_sg2_c2_GenObjNest_00062cd0_1, value2->f_5ac) != 0)
  {
    offset = GT_LOAD_P(GenObj_sg2_c2_GenObjNest_00062cd0_1, value2->f_5ac)->f_5c8;
    frame.f_54 = gen_callee_723618_000f81b4(((void *) value2) + 0x458c);
    GT_STORE_P(frame.f_60 , ((void *) value2) + 0x44a0);
    GT_STORE_P(frame.f_5c , ((void *) value2) + 0x44dc);
    GT_STORE_P(frame.f_58 , ((void *) value2) + 0x44bc);
    frame.f_50 = 0;
    frame.f_4c = 0;
    frame.f_48 = 0;
    frame.f_40 = 0;
    frame.f_3c = 0;
    frame.f_3b = 0;
    frame.f_44 = value;
    fvalue = gen_callee_737348_0008f6c0(((void *) value2) + 0x600);
    gen_callee_8efd29_000f813c(fvalue, ((void *) value2) + 0x458c);
    gen_callee_abef81_00085f64((GenObj_sg2_c2_arg1_0bc5aa *) (((u8 *) value2) + 0x4584), &frame.f_60, (GenObj_sg2_c2_arg1_0bc5aa *) (((u8 *) value2) + 0x45d4));
    gen_callee_28397c_00112efc((GenObj_sg2_c2_arg1_0bc5aa *) (((u8 *) value2) + 0x45dc), &frame.f_60, (GenObj_sg2_c2_arg1_0bc5aa *) (((u8 *) value2) + 0x45d4), offset + 0x1c);
  }
  return;
}
