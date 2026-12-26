/* GT PSP EBOOT 0x00058cdc - leaf helper */
#include "gen_sg2_chunk1.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

u32 gen_sg2_chunk1_00058cdc(GenObj_sg2_chunk1_arg0_6b1aa1 *object, s32 value2, void *value3, u32 value4, u32 value5)
{
  u8 word;
  GenObj_sg2_chunk1_00058cdc_ptr *entry;
  s32 state;
  s32 offset;
  s32 offset2;
  GenObj_sg2_chunk1_00058cdc_tmp4 *entry2;
  s32 state2;
  gen_callee_a875ed_003304e0(((void *) object) + 8);
  entry = (void *) GT_LOAD_P(GenObj_sg2_chunk1_00058cdc_tmp4, object->f_0);
  state2 = ((u32 *) entry)[value2 + 7];
  if (state2 == (-1))
  {
    offset2 = entry->f_4;
    if (offset2 < 4)
    {
      state2 = entry->f_0 + (offset2 * 0x188);
      gen_callee_830732_00059480(state2, gen_str_0049b574);
      gen_callee_a58c41_00059b04(state2);
      GT_LOAD_P(GenObj_sg2_chunk1_00058cdc_tmp4, object->f_0)->f_4 = offset2 + 1;
      entry = (void *) GT_LOAD_P(GenObj_sg2_chunk1_00058cdc_tmp4, object->f_0);
      state2 = offset2;
    }
    ((u32 *) entry)[value2 + 7] = state2;
  }
  else
  {
    ((u32 *) entry)[value2 + 7] = state2;
  }
  gen_callee_bdf83c_0033057c(((void *) object) + 8);
  if (state2 != (-1))
  {
    entry2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_chunk1_00058cdc_tmp4, object->f_0)->f_0_ptr1) + (state2 * 0x188);
    offset2 = entry2->f_1c;
    if (offset2 != (-1))
    {
      gen_callee_872a4b_0005dc2c(GT_LOAD_P(void, object->f_4_ptr), offset2, 0);
      offset = 0;
      state = object->f_4;
      while (state = gen_callee_02cc02_0005a4c4(state, offset2), state != 3)
      {
        gen_callee_1bd57e_0032a2b8(10000);
        word = offset == 0x15;
        offset = offset + 1;
        if (word)
        {
          return 0;
        }
        state = object->f_4;
      }

    }
    offset2 = gen_callee_c242cc_0008abe0(value3, 0);
    state = gen_callee_811b44_0008abf4(value3, 0, 0);
    if (offset2 == 0)
    {
      return 0;
    }
    if (state != 0)
    {
      gen_callee_0aca25_00059b58(entry2, offset2, state);
      state2 = gen_callee_e088d3_0005e150(GT_LOAD_P(void, object->f_4_ptr), state2);
      offset2 = 0;
      if (state2 != 0)
      {
        state2 = entry2->f_1c;
        while (1)
        {
          if ((state2 != (-1)) && ((state = gen_callee_02cc02_fix100eee_0005a4c4(GT_LOAD_P(void, object->f_4_ptr), state2), state != 3)))
          {
            gen_callee_5bb6b0_0005a68c(GT_LOAD_P(void, object->f_4_ptr), state2, value4, value5);
            return 1;
          }
          gen_callee_1bd57e_0032a2b8(10000);
          word = offset2 == 0x3e9;
          offset2 = offset2 + 1;
          if (word)
            break;
          state2 = entry2->f_1c;
        }

      }
    }
  }
  return 0;
}
