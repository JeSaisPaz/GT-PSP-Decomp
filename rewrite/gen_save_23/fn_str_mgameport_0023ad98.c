/* GT PSP EBOOT 0x0023ad98 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mgameport_0023ad98(s32 value, s32 value2)
{
  GenFrame_0023ad98 frame;
  s32 state;
  u32 *handle;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_651f1a_fix75a697_0028e114(gen_arru32_004f282c, gen_str_004a9a04, 0x98, gen_func_0023a9b0, gen_code_0023c940, gen_code_0023a9d4);
      gen_callee_664319_0028e114(gen_arru32_004f2814, gen_str_004a9a18, 0x38, gen_code_0023aa68, gen_code_0023c850, gen_code_0023aa8c);
      gen_callee_664319_0028e114(gen_arru32_004f27fc, gen_str_004a9a2c, 0x108, gen_code_0023ab20, gen_code_0023c640, gen_code_0023ab44);
      gen_callee_664319_0028e114(gen_arru32_004f27e4, gen_str_004a9a3c, 0x10c, gen_code_0023abe0, gen_code_0023c518, gen_code_0023ac04);
      gen_callee_b22c20_00381eb8(gen_arru32_004f2848, gen_arru8_0048a804, frame.f_1f);
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    handle = ((void *) GT_LOAD_P(void, gen_ptr_004f2848)) + (-0xc);
    if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_311373_0035c804(((void *) GT_LOAD_P(void, gen_ptr_004f2848)) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(handle, &frame.f_20);
    }
  }
  return;
}
