/* GT PSP EBOOT 0x003bddfc - leaf helper */
#include "gen_r7u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r7u_sample_003bddfc(GenObj_r7u_sample_arg0_2a50a9 *value)
{
  GenFrame_003bddfc frame;
  void *handle;
  handle = (void *) GT_LOAD_P(void, value->f_4_ptr);
  if (handle != 0)
  {
    gen_callee_0038fcd8(frame.f_1c, value->f_8, frame.f_1f);
    gen_callee_003bdcb4(handle, frame.f_1c);
    if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00571298) && ((handle = gen_callee3_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), handle < ((void *) 1))))
    {
      gen_callee_0038f554(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
    }
    value->f_4 = 0;
  }
  return;
}
