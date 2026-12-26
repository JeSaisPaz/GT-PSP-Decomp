/* GT PSP EBOOT 0x00425c6c - leaf helper */
#include "gen_bulk2_3d_x.h"

void gen_3d_x_00425c6c(u8 *value, u32 *object2)
{
  if (((void *) (value + 0x18)) == object2)
  {
    return;
  }
  gen_callee_00257ad8(value + 0x18, *object2);
  return;
}
