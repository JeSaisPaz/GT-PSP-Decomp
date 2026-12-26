/* GT PSP EBOOT 0x002cab40 - leaf helper */
#include "p3_alclean_05.h"
void p3al_p3_alclean_05_002cab40(void *value, s32 value2, u32 value3)
{
  LocalView_p3_alclean_05_002cab40_tmp *object_ptr;
  void *aux_ptr;
  object_ptr = (value2 * 0xf0) + value;
  if (object_ptr->s8_4f5 == '\0')
  {
    aux_ptr = (value + (value2 * 0xf0)) + 0x420;
    object_ptr->u8_4f5 = 1;
    object_ptr->u32_4c8 = value3;
    FUN_00320238(value3);
    FUN_002caa1c(value, aux_ptr);
    FUN_002caa8c(value, aux_ptr);
    return;
  }
  return;
}
