/* GT PSP EBOOT 0x00080788 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00080788(GenObj_front_08_arg0_0691be *value, u32 value2, void *value3)
{
  GenFrame_00080788 frame;
  s32 state;
  u32 result;
  s32 state2;
  u32 result2;
  s32 state3;
  s32 state4;
  u32 result3;
  (void) value2;
  state = gen_callee_e67389_002be690(value3);
  if (state == 0x4c505242)
  {
    gen_callee_ec17c4_002be730(frame.f_70, value3, 0);
    result3 = gen_callee_68126d_002be900(frame.f_70);
    gen_callee_a72509_002be6dc(frame.f_70);
    gen_callee_59d628_00080758(value, result3);
  }
  else
    if (state == 0x52454e44)
  {
    gen_callee_ec17c4_002be730(frame.f_4c, value3, 0);
    frame.f_38 = gen_callee_414944_002be894(frame.f_4c);
    gen_callee_a72509_002be6dc(frame.f_4c);
    gen_callee_ec17c4_002be730(frame.f_50, value3, 1);
    result = gen_callee_414944_002be894(frame.f_50);
    gen_callee_a72509_002be6dc(frame.f_50);
    gen_callee_ec17c4_002be730(frame.f_54, value3, 2);
    frame.f_3c = gen_callee_414944_002be894(frame.f_54);
    gen_callee_a72509_002be6dc(frame.f_54);
    gen_callee_ec17c4_002be730(frame.f_58, value3, 3);
    frame.f_40 = gen_callee_414944_002be894(frame.f_58);
    gen_callee_a72509_002be6dc(frame.f_58);
    gen_callee_ec17c4_002be730(frame.f_5c, value3, 4);
    state = gen_callee_414944_002be894(frame.f_5c);
    gen_callee_a72509_002be6dc(frame.f_5c);
    gen_callee_ec17c4_002be730(frame.f_60, value3, 5);
    state2 = gen_callee_414944_002be894(frame.f_60);
    gen_callee_a72509_002be6dc(frame.f_60);
    gen_callee_ec17c4_002be730(frame.f_64, value3, 6);
    result2 = gen_callee_414944_002be894(frame.f_64);
    gen_callee_a72509_002be6dc(frame.f_64);
    gen_callee_ec17c4_002be730(frame.f_68, value3, 7);
    state3 = gen_callee_414944_002be894(frame.f_68);
    gen_callee_a72509_002be6dc(frame.f_68);
    gen_callee_ec17c4_002be730(frame.f_6c, value3, 8);
    state4 = gen_callee_414944_002be894(frame.f_6c);
    gen_callee_a72509_002be6dc(frame.f_6c);
    value->f_10 = (((value->f_10 & 0xfffffff8) | (frame.f_38 & 1)) | ((result & 1) << 1)) | ((result2 & 1) << 2);
    if (state2 == 0)
    {
      if (state4 == 0)
      {
        result = 0x80;
        if (state3 == 0)
        {
          if (frame.f_3c != 0)
          {
            result = 0;
          }
          if (frame.f_40 == 0)
          {
            result = result | 8;
          }
          if (state == 0)
          {
            result = result | 1;
          }
        }
        else
        {
          if (frame.f_3c == 0)
          {
            value->f_c = 0x10080;
            return 0;
          }
          result = 0x10000;
        }
      }
      else
      {
        result = 0x80;
        if (frame.f_3c != 0)
        {
          result = 0;
        }
        if (frame.f_40 == 0)
        {
          result = result | 0x10;
        }
        if (state == 0)
        {
          result = result | 2;
        }
      }
    }
    else
    {
      result = 0x20;
      if (frame.f_40 != 0)
      {
        result = 0;
      }
      if (state == 0)
      {
        result = result | 4;
      }
    }
    value->f_c = result;
  }
  else
    if (state == 0x44495350)
  {
    gen_callee_ec17c4_002be730(frame.f_48, value3, 0);
    result = gen_callee_414944_002be894(frame.f_48);
    gen_callee_a72509_002be6dc(frame.f_48);
    value->f_10 = (value->f_10 & 0xfffffff7) | ((result & 1) << 3);
  }
  return 0;
}
