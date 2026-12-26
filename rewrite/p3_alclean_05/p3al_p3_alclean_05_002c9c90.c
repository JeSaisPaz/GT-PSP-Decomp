/* GT PSP EBOOT 0x002c9c90 - leaf helper */
#include "p3_alclean_05.h"
void p3al_p3_alclean_05_002c9c90(void *value, s32 value2)
{
  void *aux_ptr;
  LocalView_p3_alclean_05_002c9c90_tmp2 *object_ptr;
  object_ptr = (value2 * 0xf0) + value;
  aux_ptr = (value + (value2 * 0xf0)) + 0x420;
  if (((u8) object_ptr->s8_4f5) != '\0')
  {
    FUN_002c98b4(value, aux_ptr);
    FUN_00320278(object_ptr->u32_4c8);
    FUN_002c9c00(value, aux_ptr);
    FUN_002c97f4(value, aux_ptr);
    object_ptr->u8_4f5 = 0;
  }
  return;
}
