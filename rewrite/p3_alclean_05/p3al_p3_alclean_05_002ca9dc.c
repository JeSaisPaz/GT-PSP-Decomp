/* GT PSP EBOOT 0x002ca9dc - leaf helper */
#include "p3_alclean_05.h"
void p3al_p3_alclean_05_002ca9dc(void *value, s32 value2, u32 value3)
{
  LocalView_p3_alclean_05_002ca9dc_tmp *object_ptr;
  object_ptr = (value2 * 0xec) + value;
  if (object_ptr->s8_41d == '\0')
  {
    object_ptr->u8_41d = 1;
    object_ptr->u32_3e0 = value3;
    FUN_002ca96c(value, ((void *) object_ptr) + 0x334);
    return;
  }
  return;
}
