/* GT PSP EBOOT 0x000081dc - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_msceneface_000081dc(u8 *object, u32 value2, s32 value3, GenObj_front_arg3_2122f4 *object4)
{
  GenFrame_000081dc frame;
  u32 result;
  s32 word;
  GenObj_front_000081dc_ptr *entry;
  (void) value2;
  result = 0;
  if (0 < value3)
  {
    gen_callee_000078f8(frame.f_2c, gt_ptr_from_u32(value2));
    entry = GT_LOAD_P(GenObj_front_000081dc_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00494418);
      word = 0;
    }
    else
    {
      (void) word;
    }
    GT_LOAD_FN(GenVfn_000081dc_1, GT_LOAD_P(GenVt_000081dc_ptr, entry->f_0)->f_d8)(entry);
    entry = GT_LOAD_P(GenObj_front_000081dc_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00494418);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = GT_LOAD_FN(GenVfn_000081dc_2, GT_LOAD_P(GenVt_000081dc_ptr, entry->f_0)->f_dc)(entry, 0);
    if (GT_LOAD_P(GenObj_front_GenObjNest_000081dc_1, frame.f_2c[0]) == 0)
    {
      gen_callee_00257b7c(gen_str_0049448c);
    }
    gen_callee_00007a98(GT_LOAD_P(GenObj_front_GenObjNest_000081dc_1, frame.f_2c[0])->f_e8, result);
    gen_callee2_002579ec(frame.f_2c);
    result = 1;
  }
  gen_callee_00281b1c(&frame.f_30, result);
  if (((void *) object) != (&frame.f_30))
  {
    gen_callee2_00257ad8(object, frame.f_30);
  }
  return gen_callee2_002579ec(&frame.f_30);
}
