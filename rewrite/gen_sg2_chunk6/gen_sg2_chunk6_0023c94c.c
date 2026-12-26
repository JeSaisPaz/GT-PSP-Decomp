/* GT PSP EBOOT 0x0023c94c - leaf helper */
#include "gen_sg2_chunk6.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void gen_sg2_chunk6_0023c94c(GenObj_sg2_chunk6_arg0_5c4f79 *value, GenObj_sg2_chunk6_arg1_cb557a *object2)
{
  GenFrame_0023c94c frame;
  void *handle;
  s32 state;
  state = object2->f_0_s32;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9b50);
  }
  handle = gen_callee_1af693_00267ffc(state);
  state = gen_callee_939d67_0031d938(handle);
  value->f_14 = state;
  if (state == 0)
  {
    gen_callee_184202_003815e0(((void *) value) + 0x108, gen_arrs32_004f2848);
  }
  else
  {
    object2 = (void *) GT_LOAD_P(void, object2->f_0_ptr2);
    if (object2 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9b50);
    }
    GT_LOAD_FN(GenVfn_0023c94c_1, GT_LOAD_P(GenVt_0023c94c_object2, object2->f_0)->f_c)(frame.f_2c, object2);
    gen_callee_4782e4_003815e0(((void *) value) + 0x108, frame.f_2c);
    if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), frame.f_30);
    }
  }
  gen_callee_d798bd_0023ac10(value);
  return;
}
