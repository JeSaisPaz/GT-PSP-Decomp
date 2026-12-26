/* GT PSP EBOOT 0x0008f7a8 - leaf helper */
#include "p3_alclean_01.h"
void *p3al_p3_alclean_01_0008f7a8(Arg0Object_37479c *object, s32 value2)
{
  return (LocalView_p3_alclean_01_NestedView_0008f7a8_1 *) ((((u8 *) GT_LOAD_P(LocalView_p3_alclean_01_NestedView_0008f7a8_1, object->ptr_0)) + ((value2 * 1000) + (GT_LOAD_P(LocalView_p3_alclean_01_NestedView_0008f7a8_1, object->ptr_0)->s8_1 * 0x14c))) + 0x38);
}
