/* GT PSP EBOOT 0x0022b6a0 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mpdinetworkuserid_0022b6a0(u8 *object, u32 value2, s32 value3, u32 value4)
{
  GenFrame_0022b6a0 frame;
  u32 result;
  void *handle;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_5cc72d_00229338(frame.f_2c, value4);
    handle = GT_LOAD_P(void, gen_ptr_004f2648);
    if (frame.f_2c[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a87a8);
    }
    result = gen_callee_8174b1_002291b8(frame.f_2c[0]);
    handle = gen_callee_be3bc0_00305c78(handle, result);
    gen_callee_4ab686_00293a6c(&frame.f_30, handle);
    if (((void *) object) != (&frame.f_30))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_30);
    }
    gen_callee_3403e7_002579ec(&frame.f_30);
    gen_callee_5725f3_002579ec(frame.f_2c);
  }
  return;
}
