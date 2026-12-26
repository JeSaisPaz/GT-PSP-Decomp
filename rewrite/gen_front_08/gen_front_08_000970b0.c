/* GT PSP EBOOT 0x000970b0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000970b0(GenObj_front_08_arg0_f7f4e0 *object, GenObj_front_08_arg2_c76783 *object2, GenObj_front_08_arg2_c76783 *object3, GenObj_front_08_arg2_c76783 *object4)
{
  GenFrame_000970b0 frame;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  float fvalue9;
  fvalue4 = GenSubF(object3->f_0, object2->f_0);
  fvalue3 = GenSubF(object3->f_4, object2->f_4);
  fvalue = GenSubF(object3->f_8, object2->f_8);
  frame.f_28 = GenSubF(object4->f_8, object2->f_8);
  frame.f_30 = GenSubF(object4->f_0, object2->f_0);
  frame.f_2c = GenSubF(object4->f_4, object2->f_4);
  fvalue2 = GenDivF(1.0f, GenSqrtF(GenAddF(GenAddF(GenMulF(fvalue4, fvalue4), GenMulF(fvalue3, fvalue3)), GenMulF(fvalue, fvalue))));
  object->f_8 = GenMulF(fvalue, fvalue2);
  object->f_0 = GenMulF(fvalue4, fvalue2);
  object->f_4 = GenMulF(fvalue3, fvalue2);
  gen_callee_e90cb4_000956d8(&object->f_20, object, &frame.f_30);
  fvalue5 = object->f_20;
  fvalue6 = object->f_24;
  fvalue7 = object->f_28;
  fvalue9 = GenDivF(1.0f, GenSqrtF(GenAddF(GenAddF(GenMulF(fvalue5, fvalue5), GenMulF(fvalue6, fvalue6)), GenMulF(fvalue7, fvalue7))));
  object->f_28 = GenMulF(fvalue9, fvalue7);
  object->f_24 = GenMulF(fvalue9, fvalue6);
  object->f_20 = GenMulF(fvalue9, fvalue5);
  gen_callee_da477c_000956d8(((void *) object) + 0x10, &object->f_20, object);
  object->f_c = 0.0f;
  object->f_1c = 0.0f;
  object->f_2c = 0.0f;
  object->f_30 = object2->f_0;
  object->f_34 = object2->f_4;
  fvalue8 = object2->f_8;
  object->f_3c = 1.0f;
  object->f_38 = fvalue8;
  return;
}
