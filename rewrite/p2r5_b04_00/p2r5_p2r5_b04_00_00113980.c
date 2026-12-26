/* GT PSP EBOOT 0x00113980 - leaf helper */
#include "p2r5_b04_00.h"
u32 p2r5_p2r5_b04_00_00113980(void *value, s32 value2)
{
  LocalView_p2r5_b04_00_00113980_tmp *object_ptr;
  object_ptr = FUN_00123e44(*((u32 *) (((value2 * 4) + value) + 8)));
  return object_ptr->u32_6c;
}
