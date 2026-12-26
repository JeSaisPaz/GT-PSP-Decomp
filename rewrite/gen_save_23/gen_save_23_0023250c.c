/* GT PSP EBOOT 0x0023250c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_0023250c(u32 value, u32 value2, s32 value3, GenObj_save_23_arg3_15c859 *object4)
{
  GenFrame_0023250c frame;
  s32 state;
  GenObj_save_23_0023250c_ptr *entry;
  (void) value;
  if (0 < value3)
  {
    entry = GT_LOAD_P(GenObj_save_23_0023250c_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_6a1dc6_002314ec(&frame.f_18, gt_ptr_from_u32(value2));
      if (frame.f_18 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8f04);
      }
      gen_callee_562087_00230e98(frame.f_18, 0);
      gen_callee_5725f3_002579ec(&frame.f_18);
    }
    else
    {
      GT_LOAD_FN(GenVfn_0023250c_1, GT_LOAD_P(GenVt_0023250c_ptr, entry->f_0)->f_c)(&frame.f_14, entry, gt_ptr_from_u32(value3), gt_ptr_from_u32(*((u32 *) (((void *) object4) + 0x0))));
      gen_callee_1fdf6a_002314ec(&frame.f_1c, value2);
      if (frame.f_1c == 0)
      {
        gen_callee_579d10_00257b7c(gen_str_004a8f04, GT_LOAD_P(u8, frame.f_14));
      }
      gen_callee_d4e270_00230e98(frame.f_1c, GT_LOAD_P(u8, frame.f_14));
      gen_callee_5725f3_002579ec(&frame.f_1c);
      if (((GT_LOAD_P(u8, frame.f_14) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_14) + (-4), 0xffffffff), state < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_14) + (-0xc), frame.f_20);
      }
    }
  }
  return;
}
