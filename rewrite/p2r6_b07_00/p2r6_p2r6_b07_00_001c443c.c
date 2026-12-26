/* GT PSP EBOOT 0x001c443c - leaf helper */
#include "p2r6_b07_00.h"
void p2r6_p2r6_b07_00_001c443c(Arg0Object_e6f9e2 *value)
{
  LocalView_p2r6_b07_00_001c443c_tmp *object_ptr;
  if (value->s32_2c != 0)
  {
    object_ptr = FUN_00257c20(0xc, 4);
    if (object_ptr != ((void *) ((__INTPTR_TYPE__) (-8))))
    {
      object_ptr->u32_8 = value->u32_2c;
    }
    FUN_6c6e_00358078(object_ptr, ((void *) value) + 0x30);
  }
  object_ptr = FUN_0035e344(0x30);
  object_ptr->u32_14 = 0;
  GT_STORE_P(object_ptr->ptr_10 , (void *) (&object_ptr->u32_4));
  object_ptr->u32_4 = 0;
  object_ptr->u32_8 = 0;
  GT_STORE_P(object_ptr->ptr_c , (void *) (&object_ptr->u32_4));
  GT_STORE_P(object_ptr->ptr_28 , (void *) (&object_ptr->u32_1c));
  object_ptr->u32_1c = 0;
  object_ptr->u32_2c = 0;
  object_ptr->u32_20 = 0;
  GT_STORE_P(object_ptr->ptr_24 , (void *) (&object_ptr->u32_1c));
  GT_STORE_P(value->ptr_2c , (void *) ((void *) object_ptr));
  return;
}
