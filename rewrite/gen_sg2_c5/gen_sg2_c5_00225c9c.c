/* GT PSP EBOOT 0x00225c9c - leaf helper */
#include "gen_sg2_c5.h"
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

void gen_sg2_c5_00225c9c(u32 *object, s32 value2, GenObj_sg2_c5_arg2_509cb7 *object3)
{
  GenFrame_00225c9c frame;
  s32 word;
  s8 offset;
  s8 offset2;
  s8 offset3;
  u32 result;
  s32 state;
  s32 state2;
  s8 *handle;
  s8 *handle2;
  s32 word2;
  s8 offset4;
  s32 word3;
  GenObj_sg2_c5_00225c9c_ptr3 *entry;
  if (1 < value2)
  {
    entry = GT_LOAD_P(GenObj_sg2_c5_00225c9c_ptr3, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a79d8);
      state = 0;
    }
    else
    {
      (void) state;
    }
    result = GT_LOAD_FN(GenVfn_00225c9c_1, GT_LOAD_P(GenVt_00225c9c_ptr3, entry->f_0)->f_3c)(entry);
    entry = GT_LOAD_P(GenObj_sg2_c5_00225c9c_ptr3, object3->f_4);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a79d8);
    }
    state = GT_LOAD_FN(GenVfn_00225c9c_1, GT_LOAD_P(GenVt_00225c9c_ptr3, entry->f_0)->f_3c)(entry);
    frame.f_3c = gen_data_004a7b4c;
    frame.f_38 = gen_data_004a7b50;
    frame.f_34 = gen_data_004a7b54;
    frame.f_30 = gen_data_004a7b58;
    if (((s32) result) < 0)
    {
      gen_callee_fedb89_00381eb8(&frame.f_4c, gen_str_004a7b40, &frame.f_4e);
      gen_callee_90caa8_002692d4(&frame.f_48, &frame.f_4c);
      if (object != (&frame.f_48))
      {
        gen_callee_a4acde_00257ad8(object, frame.f_48);
      }
      gen_callee_3403e7_002579ec(&frame.f_48);
      if (((GT_LOAD_P(u8, frame.f_4c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_4c) + (-4), 0xffffffff), state < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_4c) + (-0xc), &frame.f_50);
      }
    }
    else
    {
      if (state < (-state))
      {
        state2 = -state;
      }
      else
      {
        state2 = state;
      }
      if (state2 < 60000000)
      {
        word3 = state2 / 10;
        offset4 = ((s8) state2) + (((s8) word3) * (-10));
      }
      else
      {
        word3 = 5999999;
        offset4 = '\t';
      }
      frame.f_30 = (((u32) frame.f_30) & 16777215) | ((((u32) ((u8) (((u32) gen_data_004a7b58) >> 0x18))) & 255) << 24);
      state2 = (word3 / 10) / 10;
      word = state2 / 10;
      word2 = word / 6;
      offset3 = (s8) (word3 / 10);
      offset = (s8) state2;
      offset2 = (s8) word;
      frame.f_30 = (((u32) (((u32) ((((u32) ((u16) ((((u32) (((u32) ((((u32) frame.f_30) >> 24) & 255)) & 255)) << 8) | (((u32) (offset4 + '0')) & 255)))) << 8) | (((u32) ((((s8) word3) + (offset3 * (-10))) + '0')) & 255))) & 16777215)) << 8) | (((u32) ((offset3 + (offset * (-10))) + '0')) & 255);
      frame.f_34 = (((u32) frame.f_34) & 16777215) | ((((u32) ((u8) (((u32) gen_data_004a7b54) >> 0x18))) & 255) << 24);
      frame.f_34 = (((u32) ((u16) ((((u32) (((u32) ((((u32) frame.f_34) >> 24) & 255)) & 255)) << 8) | (((u32) ((offset + (offset2 * (-10))) + '0')) & 255)))) << 16) | ((u16) ((((u32) (((u32) ((offset2 + (((s8) word2) * (-6))) + '0')) & 255)) << 8) | (((u32) ((s8) gen_s8_004a7b54)) & 255)));
      handle2 = (s8 *) (((u8 *) (&frame.f_38)) + 3);
      while (1)
      {
        handle = (s8 *) (((u8 *) handle2) + (-1));
        state2 = word2 / 10;
        *handle2 = (((s8) word2) + (((s8) state2) * (-10))) + '0';
        if (state2 == 0)
          break;
        handle2 = handle;
        word2 = state2;
      }

      if ((result & 1) != 0)
      {
        offset4 = '-';
        if ((-1) < state)
        {
          offset4 = '+';
        }
        *handle = offset4;
        handle2 = handle;
      }
      gen_callee_fedb89_00381eb8(&frame.f_44, handle2, &frame.f_4d);
      gen_callee_90caa8_002692d4(&frame.f_40, &frame.f_44);
      if (object != (&frame.f_40))
      {
        gen_callee_a4acde_00257ad8(object, frame.f_40);
      }
      gen_callee_3403e7_002579ec(&frame.f_40);
      if (((GT_LOAD_P(u8, frame.f_44) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_44) + (-4), 0xffffffff), state < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_44) + (-0xc), &frame.f_4f);
      }
    }
  }
  return;
}
