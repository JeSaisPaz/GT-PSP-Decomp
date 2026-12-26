/* GT PSP EBOOT 0x004073e8 - leaf helper */
#include "gen_bulk2_3d_o.h"

void gen_3d_o_004073e8(u8 *value, u32 *object2)
{
  if (((void *) (value + 0x14)) == object2)
  {
    return;
  }
  gen_callee_00257ad8(value + 0x14, *object2);
  return;
}
