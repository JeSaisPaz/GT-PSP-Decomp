/* GT PSP EBOOT 0x004717d8 - leaf helper */
#include "gen_r8u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r8u_sample_004717d8(GenObj_r8u_sample_arg0_9eba0d *object)
{
  GenFrame_004717d8 frame;
  s32 state;
  u32 *handle;
  handle = ((void *) GT_LOAD_P(void, object->f_0)) + (-0xc);
  if ((handle == gen_arru32_00573498) || ((state = gen_callee_0035c804(((void *) GT_LOAD_P(void, object->f_0)) + (-4), 0xffffffff), 0 < state)))
  {
    return;
  }
  gen_callee_00470884(handle, frame.f_20);
  return;
}
