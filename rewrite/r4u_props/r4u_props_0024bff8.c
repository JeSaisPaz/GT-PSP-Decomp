/* GT PSP EBOOT 0x0024bff8 - leaf helper */
#include "r4u_props.h"

u32 r4u_props_0024bff8(u32 value, u32 *object2)
{
  u32 word;
  (void) value;
  word = 0x80460006;
  if (object2 != 0)
  {
    r4u_callee_00331254(*object2);
    r4u_callee2_00360654(object2);
    word = 0;
  }
  return word;
}
