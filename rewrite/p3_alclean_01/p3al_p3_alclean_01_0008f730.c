/* GT PSP EBOOT 0x0008f730 - leaf helper */
#include "p3_alclean_01.h"
void *p3al_p3_alclean_01_0008f730(Arg0Object_a9e160 *object, s32 value2)
{
  return (LocalView_p3_alclean_01_NestedView_0008f730_1 *) ((((u8 *) GT_LOAD_P(LocalView_p3_alclean_01_NestedView_0008f730_1, object->ptr_0)) + ((value2 * 1000) + (GT_LOAD_P(LocalView_p3_alclean_01_NestedView_0008f730_1, object->ptr_0)->s8_1 * 0x14c))) + 0x38);
}
