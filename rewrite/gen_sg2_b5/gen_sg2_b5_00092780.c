/* GT PSP EBOOT 0x00092780 - leaf helper */
#include "gen_sg2_b5.h"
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

u32 gen_sg2_b5_00092780(GenObj_sg2_b5_arg0_da0af4 *value, GenObj_sg2_b5_arg1_41d1ea *value2, u32 value3)
{
  u8 word;
  void *handle;
  s32 offset;
  GenObj_sg2_b5_00092780_tmp3 *entry;
  s32 state;
  s32 state2;
  if (value->f_6c == 0)
  {
    word = 0;
  }
  else
    if (value->f_a8 == '\0')
  {
    if (value->f_c == '\0')
    {
      word = 0;
      handle = gen_callee_0d001b_00127b10(value->f_6c);
      gen_callee_7aba49_001274b0(value2, handle);
      gen_callee_eab37c_00127440(value2);
      value2->f_e = 1;
    }
    else
      if (value->f_b == '\0')
    {
      word = 1;
      handle = gen_callee_0d001b_00127b10(value->f_6c);
      gen_callee_7aba49_001274b0(value2, handle);
    }
    else
    {
      word = 0;
      handle = gen_callee_0d001b_00127b10(value->f_6c);
      gen_callee_7aba49_001274b0(value2, handle);
      gen_callee_eab37c_00127440(value2);
      value2->f_a = 1;
    }
    if (value->f_a9 != '\0')
    {
      offset = gen_callee_d68fd4_00091a88(((void *) value) + 0x70, value2);
      if (offset == 0)
      {
        value->f_a9 = 0;
        gen_callee_22c03f_00090e8c(((void *) value) + 0x70, value->f_ac);
        value->f_b0 = value->f_ac;
      }
    }
  }
  else
  {
    word = 0;
    if (value->f_a9 != '\0')
    {
      offset = gen_callee_3f5b4b_00091544(((void *) value) + 0x70, value2);
      word = 0;
      if (offset == 0)
      {
        value->f_a9 = 0;
      }
    }
  }
  gen_callee_2c0a7c_0009208c(value, value2);
  if (word)
  {
    offset = gen_callee_c201f3_00092228(value);
    if (offset == 0)
    {
      value->f_fc_u32 = 0;
    }
    else
    {
      value->f_fc = value->f_fc + 1;
    }
  }
  else
  {
    value->f_fc_u32 = 0xffffffff;
  }
  if (((value->f_60 != 0) && (value->f_6c != 0)) && (value->f_b == '\0'))
  {
    entry = gen_callee_a204ef_00127968(value->f_6c);
    offset = 0;
    if (entry->f_4 != 0)
    {
      do
      {
        state = gen_callee_227b57_00127428(entry, offset);
        state2 = offset + 1;
        if (state != 0)
        {
          GT_LOAD_FN(GenVfn_00092780_1, GT_LOAD_P(GenVt_00092780_obj1, ((GenObj_sg2_b5_00092780_obj1 *) GT_LOAD_P(void, value->f_60_ptr))->f_0)->f_c4)(GT_LOAD_P(void, value->f_60_ptr), value3, offset);
        }
        offset = state2;
      }
      while (state2 != 8);
    }
  }
  return 1;
}
