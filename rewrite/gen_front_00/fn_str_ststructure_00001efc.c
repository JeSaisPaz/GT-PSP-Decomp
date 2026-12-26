/* GT PSP EBOOT 0x00001efc - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_ststructure_00001efc(u8 *object)
{
  GenFrame_00001efc frame;
  void *handle;
  handle = gen_callee_0035e344(0x10488);
  gen_callee_00332018(handle, 0, 0x10488);
  gen_callee_00001d9c(handle);
  frame.f_2c = gen_data_004de8e4;
  gen_callee_0024f224(frame.f_28, &frame.f_2c);
  if (frame.f_28[0] == 0)
  {
    gen_callee_00257b7c(gen_str_00493dcc);
  }
  gen_callee_0024eab8(&frame.f_30, frame.f_28[0], handle, 0xffffffff, gen_arru8_00001ef4, 0);
  if (((void *) object) != (&frame.f_30))
  {
    gen_callee2_00257ad8(object, frame.f_30);
  }
  gen_callee2_002579ec(&frame.f_30);
  return gen_callee_002579ec(frame.f_28);
}
