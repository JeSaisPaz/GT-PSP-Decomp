/* GT PSP EBOOT 0x00420f04 - leaf helper */
#include "gen_bulk2_3d_w.h"

void gen_3d_w_00420f04(void *value, void *value2)
{
  for (; value != value2; value = ((void *) value) + 4)
  {
    gen_callee_00265d68(value);
  }

  return;
}
