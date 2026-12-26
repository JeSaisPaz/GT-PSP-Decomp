/* GT PSP EBOOT 0x00058a48 - leaf helper */
#include "gen_sg2_b3.h"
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

void gen_sg2_b3_00058a48(GenObj_sg2_b3_arg0_af4f32 *object, s32 value2)
{
  s32 state;
  s32 state2;
  s32 offset;
  s32 offset2;
  GenObj_sg2_b3_00058a48_tmp5 *entry;
  s32 state3;
  entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_00058a48_tmp5, object->f_0)->f_0_ptr1) + (value2 * 0x188);
  state3 = entry->f_1c;
  offset2 = 0;
  if (state3 != (-1))
  {
    offset = 0;
    do
    {
      state = gen_callee_890e69_0005956c(entry, offset);
      offset = offset + 1;
      if (state != 0)
      {
        gen_callee_c30317_0005cff8(GT_LOAD_P(s32, object->f_4), state3, offset2, state);
        offset2 = offset2 + 1;
      }
    }
    while (offset != 2);
    if (offset2 < 2)
    {
      offset = 0;
      do
      {
        state2 = gen_callee_d03f5a_00059a7c(entry, offset);
        state = offset2;
        if (state2 != 0)
        {
          gen_callee_c30317_0005cff8(GT_LOAD_P(s32, object->f_4), state3, offset2, state2);
          state = offset2 + 1;
          gen_callee_4953c3_000598cc(entry, offset2, offset);
        }
        offset = offset + 1;
        offset2 = state;
      }
      while (offset != 2);
    }
  }
  return;
}
