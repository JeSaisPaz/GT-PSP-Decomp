/* GT PSP EBOOT 0x0041dc68 - leaf helper */
#include "gen_bulk2_3d_v.h"

void gen_3d_v_0041dc68(u8 *value, u32 *object2)
{
  if (((void *) (value + 0x18)) == object2)
  {
    return;
  }
  gen_callee_00257ad8(value + 0x18, *object2);
  return;
}
