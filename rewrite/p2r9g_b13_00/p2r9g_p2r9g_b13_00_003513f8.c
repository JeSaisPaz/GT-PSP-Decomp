/* GT PSP EBOOT 0x003513f8 - leaf helper */
#include "p2r9g_b13_00.h"
void p2r9g_p2r9g_b13_00_003513f8(Arg0Object_e56b7a *value, u32 value2, u32 value3)
{
  u8 *cursor;
  LocalView_p2r9g_b13_00_003513f8_ptr *object_ptr;
  void *aux_ptr;
  u32 word;
  u32 data_word;
  cursor = (void *) GT_LOAD_P(void, value->voidptr_60);
  data_word = value->u32_2c0;
  word = value->u32_2c4;
  aux_ptr = cursor - 0x18;
  GT_STORE_P(value->ptr_60 , (void *) aux_ptr);
  *((u32 *) (cursor + (-0x14))) = value2;
  *((u32 *) (cursor + (-8))) = value3;
  *((u32 *) (cursor + (-4))) = data_word;
  *((u32 *) (cursor + (-0xc))) = word;
  *((u32 *) (cursor + (-0x18))) = word;
  *((u32 *) (cursor + (-0x10))) = data_word;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_003513f8_ptr, value->ptr_5c);
  GT_STORE_P(object_ptr->voidptr_0 , (void *) ((__INTPTR_TYPE__) (((((u32) ((__UINTPTR_TYPE__) aux_ptr)) >> 0x18) << 0x10) | 0x10000000)));
  GT_STORE_P(object_ptr->voidptr_4 , (void *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) aux_ptr)) & 0xffffff) | 0x1000000)));
  object_ptr->u32_8 = 0x1280011c;
  object_ptr->u32_c = 0x4010002;
  GT_STORE_P(value->ptr_5c , (void *) (((void *) object_ptr) + 0x10));
  return;
}
