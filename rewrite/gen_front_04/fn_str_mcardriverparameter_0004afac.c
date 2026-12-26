/* GT PSP EBOOT 0x0004afac - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mcardriverparameter_0004afac(u32 *object, u32 value2, s32 value3, GenObj_front_04_arg3_106aa8 *object4)
{
  GenFrame_0004afac frame;
  void *handle;
  s32 offset;
  GenObj_front_04_0004afac_ptr *entry;
  (void) value2;
  gen_callee_233c0a_00049660(&frame.f_34, gt_ptr_from_u32(value2));
  if (frame.f_34 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00499198);
  }
  handle = gen_callee_6b0eb2_000493d8(frame.f_34);
  gen_callee_5725f3_002579ec(&frame.f_34);
  if (value3 < 1)
  {
    offset = gen_callee_a4caae_00092fb0(handle);
    gen_callee_d63559_00381eb8(&frame.f_3c, offset + 0x80, frame.f_3e);
    gen_callee_90caa8_002692d4(&frame.f_38, &frame.f_3c);
    if (object != (&frame.f_38))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_38);
    }
    gen_callee_3403e7_002579ec(&frame.f_38);
    if (((GT_LOAD_P(u8, frame.f_3c) + (-0xc)) != gen_arru8_00570fd0) && ((offset = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff), offset < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_3c) + (-0xc), &frame.f_40);
    }
  }
  else
  {
    entry = GT_LOAD_P(GenObj_front_04_0004afac_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00499158);
      offset = 0;
    }
    else
    {
      (void) offset;
    }
    GT_LOAD_FN(GenVfn_0004afac_1, GT_LOAD_P(GenVt_0004afac_ptr, entry->f_0)->f_c)(frame.f_30, entry);
    offset = gen_callee_a4caae_00092fb0(handle);
    gen_callee_5bad31_00378830(offset + 0x80, GT_LOAD_P(u8, frame.f_30[0]), 8);
    if (((GT_LOAD_P(u8, frame.f_30[0]) + (-0xc)) != gen_arru8_00570fd0) && ((offset = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_30[0]) + (-4), 0xffffffff), offset < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_30[0]) + (-0xc), &frame.f_3f);
    }
  }
  return;
}
