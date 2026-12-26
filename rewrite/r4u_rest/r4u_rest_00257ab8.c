/* GT PSP EBOOT 0x00257ab8 - leaf helper */
#include "r4u_rest.h"

void r4u_rest_00257ab8(s32 *object, s32 *object2)
{
  s32 state;
  state = *object2;
  *object = state;
  if (state == 0)
  {
    return;
  }
  r4u_callee_00257a28(state);
  return;
}
