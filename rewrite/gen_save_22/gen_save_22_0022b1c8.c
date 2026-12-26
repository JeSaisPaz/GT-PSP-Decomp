/* GT PSP EBOOT 0x0022b1c8 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_0022b1c8(u32 *object, u32 value2, s32 value3, GenObj_save_22_arg3_ef2102 *object4)
{
  GenFrame_0022b1c8 frame;
  u32 result;
  GenObj_save_22_0022b1c8_ptr *entry;
  (void) value2;
  if (value3 == 1)
  {
    entry = GT_LOAD_P(GenObj_save_22_0022b1c8_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8378);
    }
    result = GT_LOAD_FN(GenVfn_0022b1c8_1, GT_LOAD_P(GenVt_0022b1c8_ptr, entry->f_0)->f_3c)(entry);
    result = gen_callee_54999d_0030683c(GT_LOAD_P(void, gen_ptr_004f2648), result);
    gen_callee_7fbf53_00293a6c(frame.f_1c, result);
    if (object != frame.f_1c)
    {
      gen_callee_421647_00257ad8(object, frame.f_1c[0]);
    }
    return gen_callee_3403e7_002579ec(frame.f_1c);
  }
  else
  {
    result = gen_callee_54999d_0030683c(GT_LOAD_P(void, gen_ptr_004f2648), 0);
    gen_callee_7fbf53_00293a6c(&frame.f_20, result);
    if (object != (&frame.f_20))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_20);
    }
    return gen_callee_3403e7_002579ec(&frame.f_20);
  }
}
