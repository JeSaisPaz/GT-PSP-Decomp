/* GT PSP EBOOT 0x000464bc - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mraceparameter_000464bc(u8 *object, u32 value2, s32 value3, GenObj_front_04_arg3_2836b2 *object4)
{
  GenFrame_000464bc frame;
  u32 result;
  s32 state;
  GenObj_front_04_000464bc_ptr *entry;
  (void) value2;
  if (value3 < 1)
  {
    gen_callee_68c628_00043008(&frame.f_2c, gt_ptr_from_u32(value2));
    if (frame.f_2c == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498bbc);
    }
    result = gen_callee_2195a1_00042e50(frame.f_2c);
    gen_callee_5725f3_002579ec(&frame.f_2c);
    result = gen_callee_578bd0_000d07d4(result);
    gen_callee_be5e01_00281b1c(&frame.f_30, result);
    if (((void *) object) != (&frame.f_30))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_30);
    }
    gen_callee_3403e7_002579ec(&frame.f_30);
  }
  else
  {
    gen_callee_68c628_00043008(frame.f_28, gt_ptr_from_u32(value2));
    if (frame.f_28[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498bbc);
    }
    result = gen_callee_3a9573_00042e50(frame.f_28[0]);
    gen_callee_5725f3_002579ec(frame.f_28);
    entry = GT_LOAD_P(GenObj_front_04_000464bc_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498b80);
      state = 0;
    }
    else
    {
      (void) state;
    }
    state = GT_LOAD_FN(GenVfn_000464bc_1, GT_LOAD_P(GenVt_000464bc_ptr, entry->f_0)->f_3c)(entry);
    gen_callee_206829_000d07dc(result, state != 0);
  }
  return;
}
