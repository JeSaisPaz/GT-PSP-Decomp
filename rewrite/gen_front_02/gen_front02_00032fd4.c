/* GT PSP EBOOT 0x00032fd4 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front02_00032fd4(u32 *object, u32 value2, s32 value3, GenObj_front02_arg3_93c9bb *object4, u32 *object5)
{
  GenFrame_00032fd4 frame;
  u32 result;
  s32 state;
  GenObj_front02_00032fd4_ptr *entry;
  (void) value2;
  if (value3 < 1)
  {
    result = gen_callee_0031c968(gen_arru32_004debcc, *object5);
    gen_callee2_00381eb8(&frame.f_1c, result, frame.f_1e);
    gen_callee_002692d4(&frame.f_18, &frame.f_1c);
    if (object != (&frame.f_18))
    {
      gen_callee4_00257ad8(object, frame.f_18);
    }
    gen_callee_002579ec(&frame.f_18);
    if (((GT_LOAD_P(u8, frame.f_1c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c) + (-0xc), &frame.f_20);
    }
  }
  else
  {
    entry = GT_LOAD_P(GenObj_front02_00032fd4_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00497798);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00032fd4_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_00032fd4_1, GT_LOAD_P(GenVt_00032fd4_ptr, entry->f_0)->f_c)(&frame.f_14, entry);
    result = gen_callee_0031ca54(gen_arru8_004debcc, GT_LOAD_P(u8, frame.f_14), 0xffffffff);
    *object5 = result;
    if (((GT_LOAD_P(u8, frame.f_14) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_14) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_14) + (-0xc), &frame.f_1f);
    }
  }
  return;
}
