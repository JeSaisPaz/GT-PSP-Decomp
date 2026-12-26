/* GT PSP EBOOT 0x0006b450 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006b450(GenObj_front_06_arg0_5a7016 *value)
{
  GenFrame_0006b450 frame;
  s32 state;
  u32 *handle;
  GT_STORE_P(frame.f_28[0] , gen_arru8_005712a4);
  gen_callee_31727c_003918a8(frame.f_28, ((void *) GT_LOAD_P(void, value->f_70)) + 0x130);
  handle = ((void *) GT_LOAD_P(u8, frame.f_28[0])) + (-0xc);
  if (handle != gen_arru32_00571298)
  {
    state = gen_callee_311373_0035c804(((void *) GT_LOAD_P(u8, frame.f_28[0])) + (-4), 0xffffffff);
    if (state < 1)
    {
      gen_callee_42d816_0038f554(handle, frame.f_2f);
    }
  }
  GT_STORE_P(frame.f_2c , gen_arru8_005712a4);
  gen_callee_31727c_003918a8(&frame.f_2c, ((void *) GT_LOAD_P(void, value->f_70)) + 0x134);
  handle = ((void *) GT_LOAD_P(u8, frame.f_2c)) + (-0xc);
  if ((handle != gen_arru32_00571298) && ((state = gen_callee_311373_0035c804(((void *) GT_LOAD_P(u8, frame.f_2c)) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_42d816_0038f554(handle, &frame.f_30);
  }
  return;
}
