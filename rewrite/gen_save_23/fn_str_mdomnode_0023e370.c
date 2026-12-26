/* GT PSP EBOOT 0x0023e370 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

GenObj_save_23_arg0_8c0040 *fn_str_mdomnode_0023e370(GenObj_save_23_arg0_8c0040 *object, u32 value2, void *value3, u32 value4)
{
  GenFrame_0023e370 frame;
  s32 state;
  u32 *handle;
  s32 offset;
  GT_STORE_P(object->f_0 , gen_arru8_00570fdc);
  offset = 0;
  while (1)
  {
    state = gen_callee_e31161_0023cbf8(value2);
    if (state <= offset)
      break;
    gen_callee_4abda2_0023d258(&frame.f_3c, value2, offset);
    state = frame.f_3c;
    if (frame.f_3c == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9bfc);
    }
    gen_callee_7cf77b_0023e5e4(frame.f_38, state, value3, value4);
    gen_callee_d318a3_00385054(object, frame.f_38);
    handle = (void *) (GT_LOAD_P(u8, frame.f_38[0]) + (-0xc));
    if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_38[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(handle, frame.f_40);
    }
    gen_callee_5725f3_002579ec(&frame.f_3c);
    offset = offset + 1;
  }

  return object;
}
