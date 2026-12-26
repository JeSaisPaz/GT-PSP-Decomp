/* GT PSP EBOOT 0x00220b9c - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00220b9c(GenObj_save_22_arg0_de759f *value)
{
  GenFrame_00220b9c frame;
  s32 state;
  u32 *handle;
  gen_callee_eaddcc_0021f7a8(value);
  handle = ((void *) GT_LOAD_P(void, value->f_68)) + (-0xc);
  if (handle != gen_arru32_00570fd0)
  {
    state = gen_callee_311373_0035c804(((void *) GT_LOAD_P(void, value->f_68)) + (-4), 0xffffffff);
    if (state < 1)
    {
      gen_callee_dfb6e0_0038142c(handle, frame.f_1f);
    }
  }
  handle = ((void *) GT_LOAD_P(void, value->f_64)) + (-0xc);
  if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_311373_0035c804(((void *) GT_LOAD_P(void, value->f_64)) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(handle, &frame.f_20);
  }
  gen_callee_a6c55f_002b5194(((void *) value) + 0x34);
  gen_callee_a6c55f_002b5194(((void *) value) + 0x10);
  gen_callee_812544_002b5118(value);
  return;
}
