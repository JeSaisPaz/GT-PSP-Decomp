/* GT PSP EBOOT 0x0008ea7c - leaf helper */
#include "p3_alclean_01.h"
void p3al_p3_alclean_01_0008ea7c(Arg0Object_0b5d15 *object)
{
  LocalView_p3_alclean_01_0008ea7c_ptr *object_ptr;
  s32 state;
  object_ptr = FUN_0035e344(0xb0);
  object_ptr->u32_0 = 0;
  object_ptr->u32_4 = 0;
  FUN_0008b3cc(((void *) object_ptr) + 8);
  object_ptr->u8_10 = 0;
  object_ptr->u8_11 = 0;
  FUN_0008d194(((void *) object_ptr) + 0x14);
  object_ptr->u32_8c = 0;
  object_ptr->u32_90 = 0;
  object_ptr->u32_94 = 0;
  object_ptr->u32_98 = 0;
  object_ptr->u32_9c = 0;
  object_ptr->u8_a0 = 0;
  object_ptr->u32_a4 = 0;
  object_ptr->u32_a8 = 0;
  object_ptr->u8_ac = 0;
  object_ptr->u8_ad = 0;
  GT_STORE_P(object->ptr_0 , object_ptr);
  if ((gen_u8_00571e98 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571e98), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571ea0 , (void *) gen_tbl_004bdd48);
    FUN_00360494(gen_arru8_00571e98);
  }
  GT_STORE_P(object->ptr_4 , (void *) gen_arru8_00571ea0);
  GT_STORE_P(GT_LOAD_P(LocalView_p3_alclean_01_0008ea7c_ptr, object->ptr_0)->ptr_14 , object);
  return;
}
