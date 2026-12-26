/* GT PSP EBOOT 0x002becdc - leaf helper */
#include "r5u_core.h"

void r5u_core_002becdc(s32 *object)
{
  s32 state;
  state = *object;
  if (state < 0)
  {
    return;
  }
  *object = -1;
  sceIoDclose(state);
  return;
}
