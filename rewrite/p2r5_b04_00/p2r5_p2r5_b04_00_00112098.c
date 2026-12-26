/* GT PSP EBOOT 0x00112098 - leaf helper */
#include "p2r5_b04_00.h"
void p2r5_p2r5_b04_00_00112098(void *value, u32 value2)
{
  s32 offset;
  s32 delta;
  LocalView_p2r5_b04_00_00112098_ptr *object_ptr;
  s32 distance;
  offset = FUN_00111d8c(value);
  delta = FUN_00111d9c(value);
  if (offset < delta)
  {
    distance = 0;
    object_ptr = ((offset * 4) + value) + 0x14;
    do
    {
      distance = distance + 1;
      FUN_0011201c(GT_LOAD_P(s32, object_ptr->ptr_0), value2, 0);
      object_ptr = ((void *) object_ptr) + 4;
    }
    while (distance != (delta - offset));
  }
  return;
}
