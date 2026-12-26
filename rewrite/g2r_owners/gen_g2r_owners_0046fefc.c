/* GT PSP EBOOT 0x0046fefc - leaf helper */
#include "g2r_owners.h"
void gen_g2r_owners_0046fefc(Arg0Object_9eba0d *object, s32 value2, u32 value3, u32 value4)
{
  if ((0x3ffffffcU - ((*((s32 *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (-0xc)))) - value2)) < value3)
  {
    FUN_00356ddc(value4);
  }
  return;
}
