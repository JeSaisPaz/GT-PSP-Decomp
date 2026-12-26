/* GT PSP EBOOT 0x003fe614 - leaf helper */
#include "gen_bulk2_3d_m.h"

void gen_3d_m_003fe614(void *value, void *value2)
{
  for (; value != value2; value = ((void *) value) + 4)
  {
    gen_callee2_002579ec(value);
  }

  return;
}
