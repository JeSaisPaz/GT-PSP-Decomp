/* GT PSP EBOOT 0x0023049c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_0023049c(u32 value, u32 value2, s32 value3, GenObj_save_23_arg3_d49eef *value4)
{
  GenFrame_0023049c frame;
  u32 result;
  s32 word;
  GenObj_save_23_0023049c_ptr *entry;
  (void) value;
  if (value3 == 1)
  {
    gen_callee_68ee1a_002303c4(frame.f_2c, gt_ptr_from_u32(value2));
    if (frame.f_2c[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8e80);
    }
    gen_callee_201820_00230244(frame.f_2c[0], value4);
    gen_callee_5725f3_002579ec(frame.f_2c);
  }
  else
    if (value3 == 2)
  {
    gen_callee_68ee1a_002303c4(&frame.f_30, gt_ptr_from_u32(value2));
    if (frame.f_30 == 0)
    {
      gen_callee_579d10_00257b7c(gen_str_004a8e80, value4);
    }
    gen_callee_a6b040_00230244(frame.f_30, value4);
    gen_callee_5725f3_002579ec(&frame.f_30);
    gen_callee_4690ff_002303c4(&frame.f_34, value2);
    if (frame.f_34 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8e80);
      entry = GT_LOAD_P(GenObj_save_23_0023049c_ptr, value4->f_4);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_save_23_0023049c_ptr, value4->f_4);
    }
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8e20);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = GT_LOAD_FN(GenVfn_0023049c_1, GT_LOAD_P(GenVt_0023049c_ptr, entry->f_0)->f_3c)(entry);
    gen_callee_e7b40e_002300cc(frame.f_34, result);
    gen_callee_5725f3_002579ec(&frame.f_34);
  }
  else
    if (value3 == 3)
  {
    gen_callee_68ee1a_002303c4(&frame.f_38, gt_ptr_from_u32(value2));
    if (frame.f_38 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8e80);
    }
    gen_callee_a6b040_00230244(frame.f_38, value4);
    gen_callee_5725f3_002579ec(&frame.f_38);
    gen_callee_4690ff_002303c4(&frame.f_3c, value2);
    if (frame.f_3c == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8e80);
      entry = GT_LOAD_P(GenObj_save_23_0023049c_ptr, value4->f_4);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_save_23_0023049c_ptr, value4->f_4);
    }
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8e20);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = GT_LOAD_FN(GenVfn_0023049c_1, GT_LOAD_P(GenVt_0023049c_ptr, entry->f_0)->f_3c)(entry);
    gen_callee_e7b40e_002300cc(frame.f_3c, result);
    gen_callee_5725f3_002579ec(&frame.f_3c);
    gen_callee_4690ff_002303c4(&frame.f_40, value2);
    if (frame.f_40 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8e80);
      entry = GT_LOAD_P(GenObj_save_23_0023049c_ptr, value4->f_8);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_save_23_0023049c_ptr, value4->f_8);
    }
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8e20);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = GT_LOAD_FN(GenVfn_0023049c_1, GT_LOAD_P(GenVt_0023049c_ptr, entry->f_0)->f_3c)(entry);
    gen_callee_dab284_002300d4(frame.f_40, result);
    gen_callee_5725f3_002579ec(&frame.f_40);
  }
  return;
}
