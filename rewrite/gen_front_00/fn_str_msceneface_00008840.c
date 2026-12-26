/* GT PSP EBOOT 0x00008840 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_msceneface_00008840(u32 *object, u32 value2, s32 value3, GenObj_front_arg3_746ed1 *object4)
{
  GenFrame_00008840 frame;
  u32 result;
  s32 state;
  GenObj_front_00008840_ptr *entry;
  (void) value2;
  result = 0;
  if (0 < value3)
  {
    gen_callee_000078f8(&frame.f_38, gt_ptr_from_u32(value2));
    entry = GT_LOAD_P(GenObj_front_00008840_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00494418);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00008840_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_00008840_1, GT_LOAD_P(GenVt_00008840_ptr, entry->f_0)->f_c)(&frame.f_34, entry);
    entry = GT_LOAD_P(GenObj_front_00008840_ptr, object4->f_4);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00494418);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00008840_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_00008840_1, GT_LOAD_P(GenVt_00008840_ptr, entry->f_0)->f_c)(frame.f_30, entry);
    if (GT_LOAD_P(GenObj_front_GenObjNest_00008840_1, frame.f_38) == 0)
    {
      gen_callee_00257b7c(gen_str_0049448c);
      result = 0x24590000;
    }
    else
    {
      result = GT_LOAD_P(GenObj_front_GenObjNest_00008840_1, frame.f_38)->f_e8;
    }
    result = gen_callee_00007b38(result, &frame.f_34, frame.f_30);
    if (((GT_LOAD_P(u8, frame.f_30[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_30[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_30[0]) + (-0xc), frame.f_3f);
    }
    if (((GT_LOAD_P(u8, frame.f_34) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_34) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_34) + (-0xc), &frame.f_40);
    }
    gen_callee2_002579ec(&frame.f_38);
  }
  gen_callee_00293a6c(&frame.f_3c, result);
  if (object != (&frame.f_3c))
  {
    gen_callee2_00257ad8(object, frame.f_3c);
  }
  return gen_callee2_002579ec(&frame.f_3c);
}
