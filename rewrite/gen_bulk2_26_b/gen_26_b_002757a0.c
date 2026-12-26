/* GT PSP EBOOT 0x002757a0 - leaf helper */
#include "gen_bulk2_26_b.h"

void gen_26_b_002757a0(u32 *object, GenObj_26_b_arg1_4a8cb7 *object2, s32 value3, GenObj_26_b_arg1_4a8cb7 *object4)
{
  GenFrame_002757a0 frame;
  u32 result;
  u32 result2;
  u32 offset;
  u32 state;
  s32 offset2;
  GenObj_26_b_002757a0_ptr *entry;
  u32 *handle;
  if (value3 == 0)
  {
    entry = GT_LOAD_P(GenObj_26_b_002757a0_ptr, object2->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ace38);
      offset2 = 0;
    }
    else
    {
      (void) offset2;
    }
    result = GT_LOAD_FN(GenVfn_002757a0_1, GT_LOAD_P(GenVt_002757a0_ptr, entry->f_0)->f_dc)(entry, 0);
    entry = GT_LOAD_P(GenObj_26_b_002757a0_ptr, object2->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ace38);
    }
    handle = frame.f_28;
    result2 = GT_LOAD_FN(GenVfn_002757a0_2, GT_LOAD_P(GenVt_002757a0_ptr, entry->f_0)->f_d8)(entry);
    gen_callee_002910d0(handle, result, result2, 0x10);
    if (object != handle)
    {
      gen_callee_00257ad8(object, frame.f_28[0]);
    }
  }
  else
  {
    if (value3 != 1)
    {
      return;
    }
    entry = GT_LOAD_P(GenObj_26_b_002757a0_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ace38);
      offset2 = 0;
    }
    else
    {
      (void) offset2;
    }
    offset = GT_LOAD_FN(GenVfn_002757a0_2, GT_LOAD_P(GenVt_002757a0_ptr, entry->f_0)->f_3c)(entry);
    entry = GT_LOAD_P(GenObj_26_b_002757a0_ptr, object2->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ace38);
    }
    state = GT_LOAD_FN(GenVfn_002757a0_2, GT_LOAD_P(GenVt_002757a0_ptr, entry->f_0)->f_d8)(entry);
    if (state <= offset)
    {
      gen_callee_00290ce8(&frame.f_30);
      if (object != (&frame.f_30))
      {
        gen_callee_00257ad8(object, frame.f_30);
      }
      gen_callee_002579ec(&frame.f_30);
      return;
    }
    entry = GT_LOAD_P(GenObj_26_b_002757a0_ptr, object2->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ace38);
      offset2 = 0;
    }
    else
    {
      (void) offset2;
    }
    result = GT_LOAD_FN(GenVfn_002757a0_1, GT_LOAD_P(GenVt_002757a0_ptr, entry->f_0)->f_dc)(entry, offset);
    entry = GT_LOAD_P(GenObj_26_b_002757a0_ptr, object2->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ace38);
    }
    handle = &frame.f_2c;
    offset2 = GT_LOAD_FN(GenVfn_002757a0_2, GT_LOAD_P(GenVt_002757a0_ptr, entry->f_0)->f_d8)(entry);
    gen_callee_002910d0(handle, result, offset2 - offset, 0x10);
    if (object != handle)
    {
      gen_callee_00257ad8(object, frame.f_2c);
    }
  }
  gen_callee_002579ec(handle);
  return;
}
