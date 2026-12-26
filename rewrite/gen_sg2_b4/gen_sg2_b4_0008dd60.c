/* GT PSP EBOOT 0x0008dd60 - leaf helper */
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

void gen_sg2_b4_0008dd60(GenObj_sg2_b4_arg0_118b64 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  GenObj_sg2_b4_0008dd60_tmp *entry;
  s32 idx;
  if (value->f_6b != '\0')
  {
    value->f_6b = 0;
    gen_callee_c7dc20_000923f0(GT_LOAD_P(GenObj_sg2_b4_GenObjNest_0008dd60_1, value->f_24));
    gen_callee_89caff_0008cd80(*((u32 *) ((((u8 *) value) + (value->f_70 * 4)) + 0x44)), GT_LOAD_P(GenObj_sg2_b4_GenObjNest_0008dd60_1, value->f_24)->f_f4, value->f_4, value->f_18, value2);
    entry = gen_callee_5fe5d8_000d6788(value->f_4, value->f_18);
    if (((u8) entry->f_199) == '\0')
    {
      if (value2 != '\0')
      {
        value->f_6c = 1;
        return;
      }
      idx = value->f_70;
    }
    else
    {
      idx = value->f_70;
    }
    *((u32 *) ((((u8 *) value) + (idx * 4)) + 0x50)) = 0x481907ff;
  }
  return;
}
