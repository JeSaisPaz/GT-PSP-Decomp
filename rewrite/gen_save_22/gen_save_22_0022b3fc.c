/* GT PSP EBOOT 0x0022b3fc - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_0022b3fc(u32 *object)
{
  GenFrame_0022b3fc frame;
  s32 state;
  state = gen_callee_47b756_003059c8(GT_LOAD_P(void, gen_ptr_004f2648));
  if (state == 0)
  {
    gen_callee_eedbb6_00272aac(&frame.f_20, gen_arrs32_004f2ed8);
    if (object != (&frame.f_20))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_20);
    }
    return gen_callee_3403e7_002579ec(&frame.f_20);
  }
  else
  {
    gen_callee_fefa32_0022dd60(state);
    gen_callee_9b4adf_0022e174(frame.f_1c);
    if (object != frame.f_1c)
    {
      gen_callee_421647_00257ad8(object, frame.f_1c[0]);
    }
    return gen_callee_3403e7_002579ec(frame.f_1c);
  }
}
