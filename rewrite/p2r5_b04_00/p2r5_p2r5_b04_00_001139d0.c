/* GT PSP EBOOT 0x001139d0 - leaf helper */
#include "p2r5_b04_00.h"
u32 p2r5_p2r5_b04_00_001139d0(void *value, s32 value2)
{
  LocalView_p2r5_b04_00_001139d0_tmp *object_ptr;
  object_ptr = FUN_00123e44(*((u32 *) (((value2 * 4) + value) + 8)));
  return object_ptr->u32_84;
}
