/* GT PSP EBOOT 0x00068be8 - leaf helper */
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

u32 fn_str_basic_string_substr_00068be8(u32 value, u32 value2, s32 value3)
{
  GenFrame_00068be8 frame;
  u8 word;
  u32 offset;
  u32 offset2;
  GenObj_sg2_b3_00068be8_ptr *entry;
  s32 state;
  u32 result;
  result = 0;
  if (value3 != 0)
  {
    gen_callee_250a61_0038fcd8(&frame.f_48, value3, frame.f_4c);
    offset = gen_callee_05a09b_0038fbcc(&frame.f_48, 0x3a, 0);
    offset2 = gen_callee_05a09b_0038fbcc(&frame.f_48, 0x2e, 0);
    word = offset == 0xffffffff;
    if (word)
    {
      offset = *((u32 *) (GT_LOAD_P(u8, frame.f_48) + (-0xc)));
    }
    if ((offset2 == 0xffffffff) || (offset <= offset2))
    {
      gen_callee_025617_0039079c(&frame.f_44, &frame.f_48, 0, offset);
      entry = gen_callee_3e24be_000679a4(value, GT_LOAD_P(GenObj_sg2_b3_00068be8_ptr, frame.f_44), 0);
      if ((((void *) (((GenObj_sg2_b3_00068be8_ptr *) ((void *) GT_LOAD_P(GenObj_sg2_b3_00068be8_ptr, frame.f_44) + (-0xc))))) != gen_arru8_00571298) && ((state = gen_callee_fd4175_0035c804(((GenObj_sg2_b3_00068be8_ptr *) ((void *) GT_LOAD_P(GenObj_sg2_b3_00068be8_ptr, frame.f_44) + (-4))), 0xffffffff), state < 1)))
      {
        gen_callee_42d816_0038f554(((GenObj_sg2_b3_00068be8_ptr *) ((void *) GT_LOAD_P(GenObj_sg2_b3_00068be8_ptr, frame.f_44) + (-0xc))), &frame.f_4d);
      }
    }
    else
    {
      gen_callee_025617_0039079c(&frame.f_44, &frame.f_48, 0, offset2);
      if ((*((u32 *) (GT_LOAD_P(u8, frame.f_48) + (-0xc)))) < (offset2 + 1))
      {
        gen_callee_61df07_00356edc(gen_str_0049b728);
      }
      gen_callee_025617_0039079c(frame.f_40, &frame.f_48, offset2 + 1, (offset - offset2) + (-1));
      entry = gen_callee_e1507f_000679a4(value, GT_LOAD_P(GenObj_sg2_b3_00068be8_ptr, frame.f_44), GT_LOAD_P(GenObj_sg2_b3_00068be8_ptr, frame.f_40[0]));
      if ((((void *) (((GenObj_sg2_b3_00068be8_ptr *) ((void *) GT_LOAD_P(GenObj_sg2_b3_00068be8_ptr, frame.f_40[0]) + (-0xc))))) != gen_arru8_00571298) && ((state = gen_callee_fd4175_0035c804(((GenObj_sg2_b3_00068be8_ptr *) ((void *) GT_LOAD_P(GenObj_sg2_b3_00068be8_ptr, frame.f_40[0]) + (-4))), 0xffffffff), state < 1)))
      {
        gen_callee_42d816_0038f554(((GenObj_sg2_b3_00068be8_ptr *) ((void *) GT_LOAD_P(GenObj_sg2_b3_00068be8_ptr, frame.f_40[0]) + (-0xc))), &frame.f_4e);
      }
      if ((((void *) (((GenObj_sg2_b3_00068be8_ptr *) ((void *) GT_LOAD_P(GenObj_sg2_b3_00068be8_ptr, frame.f_44) + (-0xc))))) != gen_arru8_00571298) && ((state = gen_callee_fd4175_0035c804(((GenObj_sg2_b3_00068be8_ptr *) ((void *) GT_LOAD_P(GenObj_sg2_b3_00068be8_ptr, frame.f_44) + (-4))), 0xffffffff), state < 1)))
      {
        gen_callee_42d816_0038f554(((GenObj_sg2_b3_00068be8_ptr *) ((void *) GT_LOAD_P(GenObj_sg2_b3_00068be8_ptr, frame.f_44) + (-0xc))), &frame.f_4f);
      }
    }
    result = 0;
    state = 0;
    if (entry != 0)
    {
      if (!word)
      {
        state = (value3 + offset) + 1;
      }
      result = GT_LOAD_FN(GenVfn_00068be8_1, GT_LOAD_P(GenVt_00068be8_ptr, entry->f_0)->f_28)(entry, value2, state);
    }
    if ((GT_LOAD_P(u8, frame.f_48) + (-0xc)) == gen_arru8_00571298)
    {
      return result;
    }
    state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_48) + (-4), 0xffffffff);
    if (0 < state)
    {
      return result;
    }
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_48) + (-0xc), &frame.f_50);
  }
  return result;
}
