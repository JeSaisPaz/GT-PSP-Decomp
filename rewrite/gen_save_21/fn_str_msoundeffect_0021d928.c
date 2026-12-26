/* GT PSP EBOOT 0x0021d928 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_msoundeffect_0021d928(u8 *object, u32 value2, s32 value3, GenObj_save_21_arg3_f9632b *object4)
{
  GenFrame_0021d928 frame;
  s32 word;
  GenObj_save_21_0021d928_ptr *entry;
  u32 result;
  (void) value2;
  gen_callee_05c07e_0021d818(frame.f_2c, gt_ptr_from_u32(value2));
  if (value3 < 1)
  {
    if (GT_LOAD_P(GenObj_save_21_GenObjNest_0021d928_1, frame.f_2c[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a691c);
      result = 0;
    }
    else
    {
      result = GT_LOAD_P(GenObj_save_21_GenObjNest_0021d928_1, frame.f_2c[0])->f_1c;
    }
    gen_callee_3d8a37_00283eec(&frame.f_30, GenBitsF32(result));
    if (((void *) object) != (&frame.f_30))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_30);
    }
    gen_callee_3403e7_002579ec(&frame.f_30);
  }
  else
  {
    if (GT_LOAD_P(GenObj_save_21_GenObjNest_0021d928_1, frame.f_2c[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a691c);
      entry = GT_LOAD_P(GenObj_save_21_0021d928_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_save_21_0021d928_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a68b4);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = gt_fpu_bits(GT_LOAD_FN(GenVfn_0021d928_1, GT_LOAD_P(GenVt_0021d928_ptr, entry->f_0)->f_54)(entry));
    GT_LOAD_P(GenObj_save_21_GenObjNest_0021d928_1, frame.f_2c[0])->f_1c = result;
  }
  return gen_callee_3403e7_002579ec(frame.f_2c);
}
