/* GT PSP EBOOT 0x00284e4c - leaf helper */
#include "r5_up33.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up33_00284e4c(GenObj_up33_arg0_9dde23 *value, s32 value2, u32 value3)
{
  GenFrame_00284e4c frame;
  u8 word;
  u32 offset;
  u32 offset2;
  s32 offset3;
  u32 offset4;
  offset4 = 0;
  if (value3 != 0)
  {
    offset2 = value->f_140_u32;
    do
    {
      offset = value->f_13c;
      word = offset2 < offset;
      while (1)
      {
        if (!word)
        {
          frame.f_30 = value->f_138;
          frame.f_2c = 0x1000;
          offset = gen_callee_ecc4c5_00308650(((void *) value) + 0x20, &frame.f_30);
          value->f_13c = offset;
          offset2 = 0;
          value->f_140_u32 = 0;
        }
        offset3 = value3 - offset4;
        if (offset < (offset2 + (value3 - offset4)))
        {
          offset3 = offset - offset2;
        }
        if (offset3 != 0)
          break;
        word = offset2 < offset;
        if (offset < 0x1000)
        {
          value->f_14 = 1;
          goto label_1;
        }
      }

      gen_callee_34c1d4_00375a88(value2 + offset4, ((void *) GT_LOAD_P(void, value->f_138_ptr)) + (s32) offset2, offset3);
      offset4 = offset4 + offset3;
      offset2 = offset3 + value->f_140;
      value->f_140_u32 = offset2;
    }
    while (offset4 < value3);
  }
  label_1:
  return offset4;

}
