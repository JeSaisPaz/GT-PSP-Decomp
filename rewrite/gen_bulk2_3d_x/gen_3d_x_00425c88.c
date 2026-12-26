/* GT PSP EBOOT 0x00425c88 - leaf helper */
#include "gen_bulk2_3d_x.h"

void gen_3d_x_00425c88(u8 *value, u32 *object2)
{
  if (((void *) (value + 0x1c)) == object2)
  {
    return;
  }
  gen_callee_00257ad8(value + 0x1c, *object2);
  return;
}
