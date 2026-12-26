/* GT PSP EBOOT 0x00226db4 - leaf helper */
#include "gen_sg2_b6.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void gen_sg2_b6_00226db4(u32 *object, s32 value2, GenObj_sg2_b6_arg2_9eba0d *object3)
{
  GenFrame_00226db4 frame;
  s32 state;
  s32 state2;
  u32 *handle;
  gen_callee_7fc6f1_002c8220(frame.f_30);
  if ((value2 == 1) && (((void *) GT_LOAD_P(void, object3->f_0)) != 0))
  {
    GT_LOAD_FN(GenVfn_00226db4_1, GT_LOAD_P(GenVt_00226db4_obj1, ((GenObj_sg2_b6_00226db4_obj1 *) ((void *) GT_LOAD_P(void, object3->f_0)))->f_0)->f_c)(&frame.f_34, ((GenObj_sg2_b6_00226db4_obj1 *) ((void *) GT_LOAD_P(void, object3->f_0))));
    state = gen_callee_b70350_002c7eb0(frame.f_30, GT_LOAD_P(u8, frame.f_34));
    if (((GT_LOAD_P(u8, frame.f_34) + (-0xc)) != gen_arru8_00570fd0) && ((state2 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_34) + (-4), 0xffffffff), state2 < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_34) + (-0xc), frame.f_40);
    }
  }
  else
  {
    state = gen_callee_c91afe_002c7eb0(frame.f_30, 0);
  }
  if (state == 0)
  {
    handle = &frame.f_38;
    gen_callee_7fbf53_00293a6c(handle, 0);
    if (object != handle)
    {
      gen_callee_a4acde_00257ad8(object, frame.f_38);
    }
  }
  else
  {
    handle = &frame.f_3c;
    gen_callee_6dc384_00226a84(frame.f_30);
    gen_callee_7fbf53_00293a6c(handle, 1);
    if (object != handle)
    {
      gen_callee_a4acde_00257ad8(object, frame.f_3c);
    }
  }
  gen_callee_3403e7_002579ec(handle);
  gen_callee_025765_002c80f4(frame.f_30);
  return;
}
