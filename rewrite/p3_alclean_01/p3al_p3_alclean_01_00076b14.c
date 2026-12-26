/* GT PSP EBOOT 0x00076b14 - leaf helper */
#include "p3_alclean_01.h"
u32 p3al_p3_alclean_01_00076b14(void *value, s32 value2)
{
  LocalView_p3_alclean_01_00076b14_tmp *object_ptr;
  object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((value2 * 0x38) + value) + 0x60)));
  if (object_ptr == 0)
  {
    return 0;
  }
  return object_ptr->u32_2fc;
}
