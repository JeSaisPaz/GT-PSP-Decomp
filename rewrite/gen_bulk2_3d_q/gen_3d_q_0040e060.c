/* GT PSP EBOOT 0x0040e060 - leaf helper */
#include "gen_bulk2_3d_q.h"

void gen_3d_q_0040e060(void *value, void *value2)
{
  for (; value != value2; value = ((void *) value) + 0x10)
  {
    gen_callee_001f5b74(value);
  }

  return;
}
