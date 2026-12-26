/* GT PSP EBOOT 0x002bdf40 - leaf helper */
#include "p3_alclean_05.h"
Arg0Object_f8d611 *p3al_p3_alclean_05_002bdf40(Arg0Object_f8d611 *object, u32 value2, s32 value3, u32 value4)
{
  LocalView_p3_alclean_05_002bdf40_ptr *object_ptr;
  (void) value2;
  if (value4 < 0x44)
  {
    object->s32_0 = 0;
    object->s32_4 = 0;
  }
  else
  {
    if (value3 != 0)
    {
      FUN_002bdeac(value3, value2);
    }
    object->s32_0 = value3;
    object_ptr = FUN_0035e344(0x14);
    object_ptr->u32_4 = 1;
    GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d25c0);
    object_ptr->u32_8 = 1;
    object_ptr->u32_c = value3;
    GT_STORE_P(object->ptr_4 , (void *) ((void *) object_ptr));
    FUN_2d65_0038a380(&object->s32_4, value3, value3);
  }
  return object;
}
