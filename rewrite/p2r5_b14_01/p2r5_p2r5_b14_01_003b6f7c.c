/* GT PSP EBOOT 0x003b6f7c - leaf helper */
#include "p2r5_b14_01.h"
u32 p2r5_p2r5_b14_01_003b6f7c(Arg0Object_839ba7 *value, s32 value2, Arg2Object_80b549 *object3)
{
  u16 word;
  LocalView_p2r5_b14_01_003b6f7c_tmp *object_ptr;
  object_ptr = (LocalView_p2r5_b14_01_003b6f7c_tmp *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) (((void *) value) + (value->s32_30 * 0xc))) + 4)))) + (value2 * 0x20));
  word = object_ptr->u16_1c;
  GT_STORE_P(object3->ptr_8 , ((void *) object_ptr) + 0x10);
  object3->u16_0 = word;
  object3->u32_c = 0;
  object3->u16_2 = 0;
  GT_STORE_P(object3->ptr_4 , object_ptr);
  return 1;
}
