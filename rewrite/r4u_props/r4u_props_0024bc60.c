/* GT PSP EBOOT 0x0024bc60 - leaf helper */
#include "r4u_props.h"

void r4u_props_0024bc60(R4uObj_0024bc60_object *object)
{
  R4uFrame_0024bc60 frame;
  s32 state;
  u32 *handle;
  r4u_callee_0024b6ec(object);
  handle = GT_LOAD_P(void, object->f_0) + (-0xc);
  if ((handle != r4u_arru32_00571298) && ((state = r4u_callee_0035c804(GT_LOAD_P(void, object->f_0) + (-4), 0xffffffff), state < 1)))
  {
    r4u_callee2_00331254(handle, frame.f_20);
  }
  return;
}
