/* GT PSP EBOOT 0x003b6f84 - leaf helper */
#include "g2s_split.h"
u32 gen_g2s_split_003b6f84(Arg0Object_07eb58 *value, s32 value2, Arg2Object_e8e80f *object3)
{
  u16 word;
  LocalView_g2s_split_003b6f84_tmp *object_ptr;
  object_ptr = (LocalView_g2s_split_003b6f84_tmp *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) (((void *) value) + (value->s32_48 * 0xc))) + 0x1c)))) + (value2 * 0x20));
  word = object_ptr->u16_1c;
  GT_STORE_P(object3->ptr_8 , (void *) (((void *) object_ptr) + 0x10));
  object3->u16_0 = word;
  object3->u32_c = 0;
  object3->u16_2 = 0;
  GT_STORE_P(object3->ptr_4 , (void *) object_ptr);
  return 1;
}
