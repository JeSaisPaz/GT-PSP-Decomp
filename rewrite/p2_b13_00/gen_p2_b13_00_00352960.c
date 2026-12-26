/* GT PSP EBOOT 0x00352960 - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_00352960(Arg0Object_fa340e *value)
{
  LocalView_p2_b13_00_00352960_ptr *object_ptr;
  LocalView_p2_b13_00_00352960_ptr2 *item_ptr;
  item_ptr = (void *) (((u8 *) (((void *) value) + (value->s32_d10 * 4))) + 0xd00);
  object_ptr = GT_LOAD_P(LocalView_p2_b13_00_00352960_ptr, item_ptr->ptr_0);
  object_ptr->u32_40 = object_ptr->u32_0;
  object_ptr->u32_44 = object_ptr->u32_4;
  object_ptr->u32_48 = object_ptr->u32_8;
  object_ptr->u32_4c = object_ptr->u32_c;
  object_ptr->u32_50 = object_ptr->u32_10;
  object_ptr->u32_54 = object_ptr->u32_14;
  object_ptr->u32_58 = object_ptr->u32_18;
  object_ptr->u32_5c = object_ptr->u32_1c;
  object_ptr->u32_60 = object_ptr->u32_20;
  object_ptr->u32_64 = object_ptr->u32_24;
  object_ptr->u32_68 = object_ptr->u32_28;
  object_ptr->u32_6c = object_ptr->u32_2c;
  object_ptr->u32_70 = object_ptr->u32_30;
  object_ptr->u32_74 = object_ptr->u32_34;
  object_ptr->u32_78 = object_ptr->u32_38;
  object_ptr->u32_7c = object_ptr->u32_3c;
  GT_STORE_P(item_ptr->ptr_0 , (void *) (&object_ptr->u32_40));
  return;
}
