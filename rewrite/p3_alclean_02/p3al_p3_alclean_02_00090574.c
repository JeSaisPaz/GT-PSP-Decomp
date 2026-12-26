/* GT PSP EBOOT 0x00090574 - leaf helper */
#include "p3_alclean_02.h"
void p3al_p3_alclean_02_00090574(Arg0Object_6b54f2 *object, Arg1Object_2ec340 *object2)
{
  LocalView_p3_alclean_02_00090574_tmp *object_ptr;
  u32 word;
  u32 value;
  u32 data_word;
  LocalView_p3_alclean_02_00090574_ptr *item_ptr;
  u32 *aux_ptr;
  u32 *temp_ptr;
  s32 state;
  object_ptr = FUN_0035e344(0x24);
  object_ptr->u32_1c = 0;
  GT_STORE_P(object->ptr_0 , (void *) object_ptr);
  if ((gen_u8_00571ec8 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571ec8), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571ed0 , (void *) gen_tbl_004bddd8);
    FUN_00360494(gen_arru8_00571ec8);
  }
  object2 = GT_LOAD_P(void, object2->voidptr_0);
  GT_STORE_P(object->ptr_4 , (void *) gen_arru8_00571ed0);
  temp_ptr = ((void *) object2) + 0x20;
  item_ptr = GT_LOAD_P(LocalView_p3_alclean_02_00090574_ptr, object->ptr_0);
  do
  {
    word = object2->u32_4;
    value = object2->u32_8;
    data_word = object2->u32_c;
    item_ptr->u32_0 = object2->u32_0;
    object2 = ((void *) object2) + 0x10;
    aux_ptr = ((void *) item_ptr) + 0x10;
    item_ptr->u32_4 = word;
    item_ptr->u32_8 = value;
    item_ptr->u32_c = data_word;
    item_ptr = (void *) aux_ptr;
  }
  while (((void *) object2) != temp_ptr);
  *aux_ptr = object2->u32_0;
  return;
}
