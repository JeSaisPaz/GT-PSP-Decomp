/* GT PSP EBOOT 0x0003dad0 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mreplayinfo_0003dad0(u8 *object, u32 value2, s32 value3, GenObj_front02_arg3_8013f7 *object4)
{
  GenFrame_0003dad0 frame;
  u32 result;
  u32 result2;
  u32 result3;
  s32 word;
  GenObj_front02_0003dad0_ptr *entry;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_0003d8b4(frame.f_2c, gt_ptr_from_u32(value2));
    if (frame.f_2c[0] == 0)
    {
      gen_callee_00257b7c(gen_str_00498584);
    }
    result = gen_callee_0003d77c(frame.f_2c[0]);
    gen_callee2_002579ec(frame.f_2c);
    entry = GT_LOAD_P(GenObj_front02_0003dad0_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00498520);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result2 = GT_LOAD_FN(GenVfn_0003dad0_1, GT_LOAD_P(GenVt_0003dad0_ptr, entry->f_0)->f_dc)(entry, 0);
    entry = GT_LOAD_P(GenObj_front02_0003dad0_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00498520);
    }
    result3 = GT_LOAD_FN(GenVfn_0003dad0_2, GT_LOAD_P(GenVt_0003dad0_ptr, entry->f_0)->f_d8)(entry);
    result = gen_callee_0008b374(result, result2, result3);
    gen_callee_00281b1c(&frame.f_30, result);
    if (((void *) object) != (&frame.f_30))
    {
      gen_callee4_00257ad8(object, frame.f_30);
    }
    gen_callee_002579ec(&frame.f_30);
  }
  return;
}
