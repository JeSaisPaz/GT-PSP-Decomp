/* GT PSP EBOOT 0x0022ef9c - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mdomnode_0022ef9c(GenObj_save_22_arg0_04e971 *object)
{
  GenFrame_0022ef9c frame;
  s32 state;
  state = gen_callee_e9dd57_0022e33c(object);
  if (state != 0)
  {
    gen_callee_ee3147_0023cc24(frame.f_28, ((void *) GT_LOAD_P(void, object->f_40c)) + (-4));
    if (frame.f_28[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8c60);
    }
    gen_callee_d63559_00381eb8(&frame.f_2c, state, frame.f_2f);
    gen_callee_e45145_003815e0(frame.f_28[0] + 0x44, &frame.f_2c);
    if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), &frame.f_30);
    }
    gen_callee_5725f3_002579ec(frame.f_28);
  }
  object->f_0 = 0;
  object->f_8 = 0;
  object->f_4 = 0;
  GT_STORE_P(object->f_40c_ptr1 , ((void *) GT_LOAD_P(void, object->f_40c)) + (-4));
  return gen_callee_1b47d3_002579ec((void *) GT_LOAD_P(void, object->f_40c_ptr1));
}
