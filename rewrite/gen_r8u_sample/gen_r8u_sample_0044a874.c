/* GT PSP EBOOT 0x0044a874 - leaf helper */
#include "gen_r8u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r8u_sample_0044a874(u32 value, GenObj_r8u_sample_arg1_3851fa *value2)
{
  GenFrame_0044a874 frame;
  s32 state;
  u32 *handle;
  void *handle2;
  while (value2 != 0)
  {
    gen_r8u_sample_0044a874(value, (void *) GT_LOAD_P(void, value2->f_c));
    handle2 = GT_LOAD_P(void, value2->f_8);
    handle = ((void *) GT_LOAD_P(void, value2->f_14)) + (-0xc);
    if (handle != gen_arru32_00573498)
    {
      state = gen_callee_0035c804(((void *) GT_LOAD_P(void, value2->f_14)) + (-4), 0xffffffff);
      if (state < 1)
      {
        gen_callee_00470884(handle, frame.f_2f);
      }
    }
    handle = ((void *) GT_LOAD_P(void, value2->f_10)) + (-0xc);
    if ((handle != gen_arru32_00573498) && ((state = gen_callee_0035c804(((void *) GT_LOAD_P(void, value2->f_10)) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_00470884(handle, &frame.f_30);
    }
    gen_callee2_00360654(value2);
    value2 = handle2;
  }

  return;
}
