/* GT PSP EBOOT 0x0042c9e8 - leaf helper */
#include "r8u_t16.h"

void r8u_t16_0042c9e8(GenObj_t16_arg0_9eba0d *object, s32 *object2)
{
  GenFrame_0042c9e8 frame;
  s32 state;
  u32 *handle;
  if (((void *) object) != object2)
  {
    do
    {
      handle = GT_LOAD_P(void, object->f_0) + (-0xc);
      if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(void, object->f_0) + (-4), 0xffffffff), state < 1)))
      {
        gen_callee_0038142c(handle, frame.f_30);
      }
      object = ((void *) object) + 4;
    }
    while (((void *) object) != object2);
  }
  return;
}
