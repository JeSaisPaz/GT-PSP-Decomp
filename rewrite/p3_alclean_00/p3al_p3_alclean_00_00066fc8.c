/* GT PSP EBOOT 0x00066fc8 - leaf helper */
#include "p3_alclean_00.h"
void p3al_p3_alclean_00_00066fc8(Arg0Object_436dac *value, s32 value2, u32 value3, void *value4)
{
  if (GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00066fc8_1, value->ptr_4)->s8_68 == '\0')
  {
    *((u32 *) ((((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00066fc8_1, value->ptr_4)) + ((value2 * 4))) + 0x50)) = value3;
    if (value4 == 0)
    {
      value4 = (LocalView_p3_alclean_00_NestedView_00066fc8_1 *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00066fc8_1, value->ptr_4)) + 0x60);
    }
    GT_STORE_P(*((GT_PTR32(void) *) ((((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00066fc8_1, value->ptr_4)) + ((value2 * 4))) + 0x58)), value4);
  }
  return;
}
