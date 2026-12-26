/* GT PSP EBOOT 0x0008bc28 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0008bc28(GenObj_front_08_arg0_f3edaa *object)
{
  u32 state;
  u32 state2;
  u32 state3;
  u32 state4;
  u32 state5;
  u32 state6;
  u32 state7;
  u32 state8;
  u32 state9;
  s32 state10;
  u32 word;
  u32 state11;
  if (object != 0)
  {
    state11 = object->f_d8;
    state = gen_callee_6ef94b_000d0800();
    state2 = gen_callee_7a0cb8_0008b390();
    state3 = gen_callee_f6fbeb_00090020();
    state4 = gen_callee_624a2f_0009d978();
    state5 = gen_callee_97c4b2_000a2c78();
    state6 = gen_callee_cf9b5a_0009d954();
    state7 = gen_callee_82ff9b_000cc6a4();
    state11 = gen_callee_96108b_00094874((((state11 << 0x18) | (((state11 >> 8) & 0xff) << 0x10)) | (((state11 >> 0x10) & 0xff) << 8)) | (state11 >> 0x18));
    state8 = gen_callee_575e13_000935c8();
    state9 = gen_callee_3696bf_00094230();
    word = object->f_0;
    if ((((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18)) == 0x52504c59) && ((state10 = gen_callee_294649_0008bc14(object), state10 != 0)))
    {
      state10 = gen_callee_4715a0_0009f64c();
      word = object->f_10;
      if (((s32) ((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18))) <= state10)
      {
        word = object->f_98;
        if (state != ((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18)))
        {
          return 0;
        }
        state = object->f_9c;
        if (state2 != ((((state << 0x18) | (((state >> 8) & 0xff) << 0x10)) | (((state >> 0x10) & 0xff) << 8)) | (state >> 0x18)))
        {
          return 0;
        }
        state = object->f_a8;
        if (state3 != ((((state << 0x18) | (((state >> 8) & 0xff) << 0x10)) | (((state >> 0x10) & 0xff) << 8)) | (state >> 0x18)))
        {
          return 0;
        }
        state = object->f_b8;
        if (state4 != ((((state << 0x18) | (((state >> 8) & 0xff) << 0x10)) | (((state >> 0x10) & 0xff) << 8)) | (state >> 0x18)))
        {
          return 0;
        }
        state = object->f_c0;
        if (state5 != ((((state << 0x18) | (((state >> 8) & 0xff) << 0x10)) | (((state >> 0x10) & 0xff) << 8)) | (state >> 0x18)))
        {
          return 0;
        }
        state = object->f_c4;
        if (state6 != ((((state << 0x18) | (((state >> 8) & 0xff) << 0x10)) | (((state >> 0x10) & 0xff) << 8)) | (state >> 0x18)))
        {
          return 0;
        }
        state = object->f_e4;
        state = (((state << 0x18) | (((state >> 8) & 0xff) << 0x10)) | (((state >> 0x10) & 0xff) << 8)) | (state >> 0x18);
        if (state == 0)
        {
          state = object->f_c8;
        }
        else
        {
          if (state7 != state)
          {
            return 0;
          }
          state = object->f_c8;
        }
        if (state11 == ((((state << 0x18) | (((state >> 8) & 0xff) << 0x10)) | (((state >> 0x10) & 0xff) << 8)) | (state >> 0x18)))
        {
          state = object->f_d0;
          if (state8 != ((((state << 0x18) | (((state >> 8) & 0xff) << 0x10)) | (((state >> 0x10) & 0xff) << 8)) | (state >> 0x18)))
          {
            return 0;
          }
          state = object->f_d4;
          if (state9 == ((((state << 0x18) | (((state >> 8) & 0xff) << 0x10)) | (((state >> 0x10) & 0xff) << 8)) | (state >> 0x18)))
          {
            return 1;
          }
        }
      }
    }
  }
  return 0;
}
