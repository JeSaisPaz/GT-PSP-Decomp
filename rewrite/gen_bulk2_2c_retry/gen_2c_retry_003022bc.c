/* GT PSP EBOOT 0x003022bc - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_003022bc(GenObj_2c_retry_arg0_7ad8d8 *value, GenObj_2c_retry_arg1_61870f *value2, s32 value3)
{
  GenFrame_003022bc frame;
  void *handle;
  void *handle2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  handle2 = ((void *) value) + 0x30;
  handle = ((void *) value) + 0x3c;
  frame.f_54[0] = gen_callee_943e26_00441e40(value, GT_LOAD_P(GenObj_2c_retry_GenObjNest_003022bc_1, value2->f_d8)->f_60);
  frame.f_40 = frame.f_54[0];
  gen_callee_24f06e_00442718(handle2, frame.f_54, (s32) (((u64) frame.f_54[0]) >> 0x20));
  frame.f_5c = gen_callee_5effb7_00446c84(((void *) value) + 0xc, ((void *) value2) + 0x5c);
  frame.f_40 = frame.f_5c;
  gen_callee_0c71be_004475c8(handle, (s32) frame.f_5c, (s32) (((u64) frame.f_5c) >> 0x20));
  fvalue = (float) gen_callee_f828ba_003b7ec4(handle2, value);
  fvalue2 = (float) gen_callee_f828ba_003b7ec4(handle, ((void *) value) + 0xc);
  fvalue3 = GenDivF(1.0f, GenAddF(fvalue, fvalue2));
  frame.f_60 = fvalue3;
  gen_callee_7b7a8d_00446cd0(handle2, &frame.f_60);
  frame.f_60 = fvalue3;
  gen_callee_7b7a8d_00446cd0(handle, &frame.f_60);
  value->f_64 = GenMulF(fvalue3, value->f_64);
  gen_callee_e1ee14_003017f0(value->f_60, (((value->f_6c & 0x3fffff) >> 0xc) * 0x18) + value3, value);
  return;
}
