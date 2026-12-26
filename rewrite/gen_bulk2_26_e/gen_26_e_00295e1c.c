/* GT PSP EBOOT 0x00295e1c - leaf helper */
#include "gen_bulk2_26_e.h"

u32 gen_26_e_00295e1c(u8 *object, u32 value2, s32 value3, GenObj_26_e_arg3_ce091d *value4)
{
  GenFrame_00295e1c frame;
  u32 result;
  s32 word;
  u32 result2;
  GenObj_26_e_00295e1c_ptr *entry;
  (void) value2;
  if (value3 == 2)
  {
    gen_callee_00294674(&frame.f_28, value2);
    if (frame.f_28 == 0)
    {
      gen_callee_00257b7c(gen_str_004ae3cc);
      entry = GT_LOAD_P(GenObj_26_e_00295e1c_ptr, value4->f_4);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_26_e_00295e1c_ptr, value4->f_4);
    }
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ae328);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result2 = GT_LOAD_FN(GenVfn_00295e1c_1, GT_LOAD_P(GenVt_00295e1c_ptr, entry->f_0)->f_3c)(entry);
    result2 = gen_callee_00295cb0(frame.f_28, value4, result2, 0xffffffff);
    gen_callee2_002579ec(&frame.f_28);
  }
  else
    if (value3 == 3)
  {
    gen_callee_00294674(&frame.f_2c, value2);
    if (frame.f_2c == 0)
    {
      gen_callee_00257b7c(gen_str_004ae3cc);
      entry = GT_LOAD_P(GenObj_26_e_00295e1c_ptr, value4->f_4);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_26_e_00295e1c_ptr, value4->f_4);
    }
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ae328);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result2 = GT_LOAD_FN(GenVfn_00295e1c_1, GT_LOAD_P(GenVt_00295e1c_ptr, entry->f_0)->f_3c)(entry);
    entry = GT_LOAD_P(GenObj_26_e_00295e1c_ptr, value4->f_8);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ae328);
    }
    result = GT_LOAD_FN(GenVfn_00295e1c_1, GT_LOAD_P(GenVt_00295e1c_ptr, entry->f_0)->f_3c)(entry);
    result2 = gen_callee_00295cb0(frame.f_2c, value4, result2, result);
    gen_callee2_002579ec(&frame.f_2c);
  }
  else
  {
    result2 = 0xffffffff;
    if (value3 == 1)
    {
      gen_callee_00294674(&frame.f_24, value2);
      if (frame.f_24 == 0)
      {
        gen_callee_00257b7c(gen_str_004ae3cc);
      }
      result2 = gen_callee_00295cb0(frame.f_24, value4, 0, 0xffffffff);
      gen_callee2_002579ec(&frame.f_24);
    }
  }
  gen_callee_00281b1c(&frame.f_30, result2);
  if (((void *) object) != (&frame.f_30))
  {
    gen_callee_00257ad8(object, frame.f_30);
  }
  return gen_callee_002579ec(&frame.f_30);
}
