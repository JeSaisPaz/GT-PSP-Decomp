/* GT PSP EBOOT 0x00409c90 - leaf helper */
#include "gen_bulk2_3d_p.h"

void gen_3d_p_00409c90(GenObj_3d_p_arg0_31e67e *object, s32 *object2)
{
  GenFrame_00409c90 frame;
  s32 state;
  while (((void *) object) != object2)
  {
    gen_callee_003e1888(object->f_0, object->f_4, frame.f_20);
    state = object->f_0;
    object = ((void *) object) + 0xc;
    if (state != 0)
    {
      gen_callee_00331254(state);
    }
  }

  return;
}
