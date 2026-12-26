/* GT PSP EBOOT 0x0021f5f8 - leaf helper */
#include "gen_sg2_c5.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void gen_sg2_c5_0021f5f8(u32 *object, u32 value2, s32 value3, GenObj_sg2_c5_arg3_ad2738 *object4)
{
  GenFrame_0021f5f8 frame;
  void *handle;
  s32 state;
  u32 result;
  GenObj_sg2_c5_0021f5f8_ptr *entry;
  (void) value2;
  frame.f_40[0] = 0;
  frame.f_40[1] = 0;
  frame.f_40[2] = 0;
  frame.f_40[3] = 0;
  frame.f_40[4] = 0;
  handle = gen_callee_ad0061_002b82b8(gen_arru8_004a6ac0);
  if (handle != 0)
  {
    state = gen_callee_221c2d_002b8608(handle, frame.f_40);
    if (state != 0)
    {
      if (value3 < 1)
      {
        result = gen_callee_ac741c_0031c968(gen_arru32_004f24cc, frame.f_40[0]);
        gen_callee_d63559_00381eb8(&frame.f_4c, result, frame.f_4e);
        gen_callee_90caa8_002692d4(&frame.f_48, &frame.f_4c);
        if (object != (&frame.f_48))
        {
          gen_callee_a4acde_00257ad8(object, frame.f_48);
        }
        gen_callee_3403e7_002579ec(&frame.f_48);
        if (((GT_LOAD_P(u8, frame.f_4c) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_4c) + (-4), 0xffffffff) < 1)))
        {
          gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_4c) + (-0xc), &frame.f_50);
        }
      }
      else
      {
        entry = GT_LOAD_P(GenObj_sg2_c5_0021f5f8_ptr, object4->f_0);
        if (entry == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004a6a48);
          state = 0;
        }
        else
        {
          (void) state;
        }
        GT_LOAD_FN(GenVfn_0021f5f8_1, GT_LOAD_P(GenVt_0021f5f8_ptr, entry->f_0)->f_c)(&frame.f_44, entry);
        state = gen_callee_1deb83_0031ca54(gen_arru8_004f24cc, GT_LOAD_P(u8, frame.f_44), 0xffffffff);
        if ((-1) < state)
        {
          frame.f_40[0] = state;
          gen_callee_445ec6_002b7e30(handle, frame.f_40);
        }
        if (((GT_LOAD_P(u8, frame.f_44) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_44) + (-4), 0xffffffff) < 1)))
        {
          gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_44) + (-0xc), &frame.f_4f);
        }
      }
    }
  }
  return;
}
