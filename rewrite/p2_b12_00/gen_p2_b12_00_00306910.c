/* GT PSP EBOOT 0x00306910 - leaf helper */
#include "p2_b12_00.h"
u32 gen_p2_b12_00_00306910(Arg0Object_cd63f9 *object, u32 value2)
{
  u32 offset;
  u32 state;
  FUN_003304e0(((void *) object) + 0x48);
  if (value2 != 0)
  {
    state = object->u32_4;
    offset = (object->u32_0 + 1) & 0xf;
    ((u32 *) object)[object->u32_0 + 2] = value2;
    object->u32_0 = offset;
    if (offset == state)
    {
      object->u32_4 = (offset + 1) & 0xf;
    }
  }
  return FUN_0033057c(((void *) object) + 0x48);
}
