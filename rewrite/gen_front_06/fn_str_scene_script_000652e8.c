/* GT PSP EBOOT 0x000652e8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_scene_script_000652e8(GenObj_front_06_arg0_495774 *value)
{
  void *handle;
  void *handle2;
  handle2 = ((void *) value) + 0x74;
  handle = ((void *) value) + 0x1b0;
  gen_callee_378738_00077d88(0x1000);
  gen_callee_b50c20_00065254(value);
  gen_callee_285030_00065d40(handle);
  gen_callee_562817_00065f64(handle, 2, 1);
  gen_callee_430d04_00076cb0(handle2, 1, 0, 0);
  gen_callee_68ca47_00076cd0(handle2, ((void *) value) + 0x80);
  gen_callee_7f26b7_00065d04(handle, ((void *) value) + 0x90);
  gen_callee_1a4c2c_00065d10(handle, ((void *) value) + 0x28);
  gen_callee_e49fab_00065d1c(handle, ((void *) value) + 0x1a0);
  gen_callee_c9ed93_00065ccc(handle, value->f_1bc);
  gen_callee_31352d_00065ce8(handle, value->f_1c0);
  gen_callee_c04f50_00065d28(handle, handle2);
  gen_callee_f44a4e_00065e60(handle, gen_str_0049b630);
  return gen_callee_bb629e_00065d58(handle);
}
