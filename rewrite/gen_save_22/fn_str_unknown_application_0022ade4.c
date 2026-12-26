/* GT PSP EBOOT 0x0022ade4 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_unknown_application_0022ade4(u32 value, u32 value2, s32 value3, GenObj_save_22_arg3_08ef86 *object4)
{
  GenFrame_0022ade4 frame;
  s32 state;
  s8 *handle;
  GenObj_save_22_0022ade4_ptr2 *entry;
  (void) value;
  (void) value2;
  GT_STORE_P(frame.f_18[0] , (void *) gen_arru8_00570fdc);
  if (value3 < 1)
  {
    handle = (void *) gen_str_004a8728;
  }
  else
  {
    entry = GT_LOAD_P(GenObj_save_22_0022ade4_ptr2, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8378);
      state = 0;
    }
    else
    {
      (void) state;
    }
    GT_LOAD_FN(GenVfn_0022ade4_1, GT_LOAD_P(GenVt_0022ade4_ptr2, entry->f_0)->f_c)(&frame.f_1c, entry);
    gen_callee_4782e4_003815e0(frame.f_18, &frame.f_1c);
    handle = GT_LOAD_P(s8, frame.f_18[0]);
    if ((GT_LOAD_P(u8, frame.f_1c) + (-0xc)) != gen_arru8_00570fd0)
    {
      state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c) + (-4), 0xffffffff);
      handle = GT_LOAD_P(s8, frame.f_18[0]);
      if (state < 1)
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1c) + (-0xc), frame.f_1e);
        handle = GT_LOAD_P(s8, frame.f_18[0]);
      }
    }
  }
  gen_callee_c27b2a_00305804(GT_LOAD_P(void, gen_ptr_004f2648), handle);
  handle = ((void *) GT_LOAD_P(s8, frame.f_18[0])) + (-0xc);
  if ((handle != gen_arrs8_00570fd0) && ((state = gen_callee_311373_0035c804(((void *) GT_LOAD_P(s8, frame.f_18[0])) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(handle, frame.f_20);
  }
  return;
}
