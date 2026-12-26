/* GT PSP EBOOT 0x00090444 - leaf helper */
#include "p3_alclean_02.h"
void *p3al_p3_alclean_02_00090444(Arg0Object_28648c *object)
{
  LocalView_p3_alclean_02_00090444_tmp *object_ptr;
  s32 state;
  object_ptr = FUN_0035e344(0x24);
  object_ptr->u32_1c = 0;
  GT_STORE_P(object->ptr_0 , object_ptr);
  if ((gen_u8_00571ec8 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571ec8), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571ed0 , (void *) gen_tbl_004bddd8);
    FUN_00360494(gen_arru8_00571ec8);
  }
  GT_STORE_P(object->ptr_4 , (void *) gen_arru8_00571ed0);
  return FUN_0009006c(object);
}
