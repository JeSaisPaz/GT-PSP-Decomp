/* GT PSP EBOOT 0x003dbb18 - leaf helper */
#include "gen_bulk2_3d_c.h"

void gen_3d_c_003dbb18(u16 *object, u16 *object2, u16 *object3)
{
  while (object != object2)
  {
    *object = *object3;
    gen_callee_003db848((void *)(object + 2), (void *)(object3 + 2));
    object = object + 8;
  }
  return;
}
