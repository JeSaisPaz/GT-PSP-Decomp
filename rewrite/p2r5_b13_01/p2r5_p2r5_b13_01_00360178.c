/* GT PSP EBOOT 0x00360178 - leaf helper */
#include "p2r5_b13_01.h"
u32 p2r5_p2r5_b13_01_00360178(Arg0Object_9eba0d *object)
{
  return *((u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (-4))))) + 4));
}
