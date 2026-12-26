/* GT PSP EBOOT 0x0008dc5c - leaf helper */
#include "gen_sg2_b4.h"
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

u32 gen_sg2_b4_0008dc5c(GenObj_sg2_b4_arg0_b19fd3 *value)
{
  u32 state;
  u32 word;
  GenObj_sg2_b4_0008dc5c_tmp3 *entry;
  s32 idx;
  state = gen_callee_12d012_000db160(value->f_4, value->f_18);
  word = 0;
  if (state != 0x481907ff)
  {
    entry = gen_callee_5fe5d8_000d6788(value->f_4, value->f_18);
    word = 0;
    if (entry->f_199 == '\0')
    {
      if ((*((u32 *) ((((u8 *) value) + (value->f_74_s32 * 4)) + 0x50))) < state)
      {
        word = 0;
      }
      else
      {
        idx = value->f_70;
        value->f_70 = value->f_74_s32;
        value->f_74_s32 = idx;
        *((u32 *) ((((u8 *) value) + (idx * 4)) + 0x50)) = state;
        entry = gen_callee_97c4d7_0008d488(value);
        word = 1;
        if (entry != 0)
        {
          if (value->f_58 < state)
          {
            word = 1;
          }
          else
          {
            gen_callee_8a94c3_0008d44c(value);
            word = 1;
          }
        }
      }
    }
  }
  return word;
}
