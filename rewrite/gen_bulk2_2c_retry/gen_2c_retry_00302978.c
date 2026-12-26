/* GT PSP EBOOT 0x00302978 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_00302978(GenObj_2c_retry_arg0_7ad8d8 *value, GenObj_2c_retry_arg1_581a84 *value2, GenObj_2c_retry_arg2_581a84 *value3, s32 value4)
{
  GenFrame_00302978 frame;
  void *handle;
  void *handle2;
  void *handle3;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  handle = ((void *) value) + 0x30;
  handle3 = ((void *) value) + 0x18;
  handle2 = ((void *) value) + 0x48;
  fvalue6 = 1.4f;
  frame.f_60 = value4;
  frame.f_84[0] = gen_callee_943e26_00441e40(value, GT_LOAD_P(GenObj_2c_retry_GenObjNest_00302978_1, value2->f_d8)->f_60);
  frame.f_70 = frame.f_84[0];
  gen_callee_24f06e_00442718(handle, frame.f_84, (s32) (((u64) frame.f_84[0]) >> 0x20));
  frame.f_8c = gen_callee_5effb7_00446c84(((void *) value) + 0xc, ((void *) value2) + 0x5c);
  frame.f_70 = frame.f_8c;
  gen_callee_1493ad_004475c8(((void *) value) + 0x3c, (s32) frame.f_8c, (s32) (((u64) frame.f_8c) >> 0x20));
  frame.f_94 = gen_callee_c491dc_00441e40(GT_LOAD_P(GenObj_2c_retry_GenObjNest_00302978_1, value3->f_d8)->f_60, handle3);
  frame.f_70 = frame.f_94;
  gen_callee_24f06e_00442718(handle2, &frame.f_94, (s32) (((u64) frame.f_94) >> 0x20));
  frame.f_9c = gen_callee_5effb7_00446c84(((void *) value) + 0x24, ((void *) value3) + 0x5c);
  frame.f_70 = frame.f_9c;
  gen_callee_0c71be_004475c8(((void *) value) + 0x54, (s32) frame.f_9c, (s32) (((u64) frame.f_9c) >> 0x20));
  if (value2->f_e6 <= value3->f_e6)
  {
    fvalue6 = 1.0f;
  }
  fvalue5 = 1.4f;
  if (value3->f_e6 <= value2->f_e6)
  {
    fvalue5 = 1.0f;
  }
  fvalue = (float) gen_callee_f828ba_003b7ec4(handle, value);
  fvalue2 = (float) gen_callee_90cfa6_003b7ec4(((void *) value) + 0x3c, ((void *) value) + 0xc);
  fvalue3 = (float) gen_callee_90cfa6_003b7ec4(handle2, handle3);
  fvalue4 = (float) gen_callee_90cfa6_003b7ec4(((void *) value) + 0x54, ((void *) value) + 0x24);
  fvalue6 = GenDivF(1.0f, GenAddF(GenMulF(fvalue6, GenAddF(fvalue, fvalue2)), GenMulF(fvalue5, GenAddF(fvalue3, fvalue4))));
  frame.f_a0 = fvalue6;
  gen_callee_7b7a8d_00446cd0(handle, &frame.f_a0);
  frame.f_a0 = fvalue6;
  gen_callee_7b7a8d_00446cd0(((void *) value) + 0x3c, &frame.f_a0);
  frame.f_a0 = fvalue6;
  gen_callee_7b7a8d_00446cd0(handle2, &frame.f_a0);
  frame.f_a0 = fvalue6;
  gen_callee_7b7a8d_00446cd0(((void *) value) + 0x54, &frame.f_a0);
  value->f_64 = GenMulF(fvalue6, value->f_64);
  gen_callee_e1ee14_003017f0(value->f_60, (((value->f_6c & 0x3fffff) >> 0xc) * 0x18) + frame.f_60, value);
  gen_callee_e1ee14_003017f0(value->f_60, frame.f_60 + ((value->f_6c >> 0x16) * 0x18), handle3);
  return;
}
