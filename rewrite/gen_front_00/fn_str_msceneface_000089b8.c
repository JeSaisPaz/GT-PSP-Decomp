/* GT PSP EBOOT 0x000089b8 - leaf helper */
#include "gen_front_00.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_msceneface_000089b8(u32 *object, u32 value2, s32 value3, GenObj_front_arg3_135f47 *object4)
{
  GenFrame_000089b8 frame;
  u32 result;
  s32 state;
  GenObj_front_000089b8_ptr *entry;
  (void) value2;
  result = 0;
  if (0 < value3)
  {
    gen_callee_000078f8(&frame.f_48, gt_ptr_from_u32(value2));
    entry = GT_LOAD_P(GenObj_front_000089b8_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00494418);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_000089b8_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_000089b8_1, GT_LOAD_P(GenVt_000089b8_ptr, entry->f_0)->f_c)(&frame.f_44, entry);
    entry = GT_LOAD_P(GenObj_front_000089b8_ptr, object4->f_4);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00494418);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_000089b8_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_000089b8_1, GT_LOAD_P(GenVt_000089b8_ptr, entry->f_0)->f_c)(frame.f_40, entry);
    entry = GT_LOAD_P(GenObj_front_000089b8_ptr, object4->f_8);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00494418);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_000089b8_ptr, entry->f_0);
    }
    result = gt_fpu_bits(GT_LOAD_FN(GenVfn_000089b8_2, GT_LOAD_P(GenVt_000089b8_ptr, entry->f_0)->f_54)(entry));
    if (GT_LOAD_P(GenObj_front_GenObjNest_000089b8_1, frame.f_48) == 0)
    {
      gen_callee_00257b7c(gen_str_0049448c);
    }
    gen_callee_00007b94(gt_fpu_from_bits(result), GT_LOAD_P(GenObj_front_GenObjNest_000089b8_1, frame.f_48)->f_e8, &frame.f_44, frame.f_40);
    if (((GT_LOAD_P(u8, frame.f_40[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_40[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_40[0]) + (-0xc), frame.f_4f);
    }
    if (((GT_LOAD_P(u8, frame.f_44) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_44) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_44) + (-0xc), &frame.f_50);
    }
    gen_callee2_002579ec(&frame.f_48);
    result = 1;
  }
  gen_callee_00281b1c(&frame.f_4c, result);
  if (object != (&frame.f_4c))
  {
    gen_callee2_00257ad8(object, frame.f_4c);
  }
  return gen_callee2_002579ec(&frame.f_4c);
}
