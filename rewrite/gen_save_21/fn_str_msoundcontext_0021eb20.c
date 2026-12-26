/* GT PSP EBOOT 0x0021eb20 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *fn_str_msoundcontext_0021eb20(u8 *object, u32 value2, s32 value3, GenObj_save_21_arg3_4c3dd9 *object4)
{
  GenFrame_0021eb20 frame;
  GenObj_save_21_0021eb20_ptr *entry;
  float fvalue;
  (void) value2;
  gen_callee_13ad27_0021e050(frame.f_2c, gt_ptr_from_u32(value2));
  if (frame.f_2c[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a6a84);
  }
  gen_callee_5725f3_002579ec(frame.f_2c);
  if (value3 < 1)
  {
    fvalue = gen_callee_c736aa_002b4834(frame.f_2c[0] + 0x14);
    gen_callee_b1b8e1_00283eec(&frame.f_30, fvalue);
    if (((void *) object) != (&frame.f_30))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_30);
    }
    return gt_ptr_from_u32(gen_callee_3403e7_002579ec(&frame.f_30));
  }
  else
  {
    entry = GT_LOAD_P(GenObj_save_21_0021eb20_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6a48);
    }
    fvalue = GT_LOAD_FN(GenVfn_0021eb20_1, GT_LOAD_P(GenVt_0021eb20_ptr, entry->f_0)->f_54)(entry);
    return gen_callee_649728_002b4828(fvalue, frame.f_2c[0] + 0x14);
  }
}
