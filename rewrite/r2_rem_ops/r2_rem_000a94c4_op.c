/* GT PSP EBOOT 0x000a94c4 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000a94c4_op(GenObj_rem_GenObjNest_000a94c4_1 *value, GenObj_rem_arg1_0e669a *object2, GenObj_rem_arg2_dcc0bc *object3, void *value4)
{
  GenFrame_000a94c4 frame;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  fvalue = gen_data_004d9108;
  fvalue6 = 1.0f;
  frame.f_48 = object3->f_8;
  frame.f_4c = object3->f_4;
  frame.f_68 = GenNegF(value->f_3e4);
  frame.f_44 = object3->f_c;
  frame.f_64 = value->f_3e0;
  frame.f_50 = object3->f_0;
  gen_callee_48050a_003490c8(&frame.f_50);
  gen_callee_227e9c_00346d90(frame.f_60, &frame.f_50, &frame.f_68);
  fvalue2 = (float) gen_callee_fbeb3b_00346bec(((void *) (((void *) value) + (value->f_3e8 * 0x28))) + 0x284, frame.f_60);
  fvalue2 = GenMulF(fvalue2, GenDivF(-1.0f, value->f_430));
  gen_callee_3c8052_000a7868(frame.f_58, object3, ((void *) (((void *) value) + (value->f_3e8 * 0x28))) + 0x284);
  fvalue5 = GenDivF(fvalue6, value->f_42c);
  fvalue3 = (float) gen_callee_89bcd0_00346bcc(frame.f_58, &frame.f_68);
  fvalue4 = 0.0f;
  fvalue7 = GenAddF(fvalue5, GenMulF(fvalue2, fvalue3));
  if (fvalue7 != 0.0f)
  {
    fvalue2 = (float) gen_callee_863a8b_00346bcc(value4, &frame.f_68);
    fvalue4 = GenDivF(GenMulF(GenNegF(GenAddF(fvalue, fvalue6)), fvalue2), fvalue7);
  }
  frame.f_70 = frame.f_68;
  frame.f_6c = frame.f_64;
  gen_callee_8d6dfe_00346560(fvalue4, &frame.f_70);
  object2->f_4 = frame.f_6c;
  object2->f_0 = frame.f_70;
  return;
}
