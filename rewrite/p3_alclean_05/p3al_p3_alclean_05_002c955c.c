/* GT PSP EBOOT 0x002c955c - leaf helper */
#include "p3_alclean_05.h"
void p3al_p3_alclean_05_002c955c(void *value, s32 value2)
{
  LocalView_p3_alclean_05_002c955c_tmp *object_ptr;
  object_ptr = (value2 * 0xec) + value;
  if (object_ptr->s8_41d != '\0')
  {
    FUN_002c94f0(value, ((void *) object_ptr) + 0x334);
    FUN_002c9404(value, ((void *) object_ptr) + 0x334);
    object_ptr->u8_41d = 0;
  }
  return;
}
