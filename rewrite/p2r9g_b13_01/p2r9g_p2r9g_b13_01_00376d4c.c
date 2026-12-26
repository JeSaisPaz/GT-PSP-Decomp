/* GT PSP EBOOT 0x00376d4c - leaf helper */
#include "p2r9g_b13_01.h"
u32 p2r9g_p2r9g_b13_01_00376d4c(void)
{
  u32 offset;
  s64 word;
  LocalView_p2r9g_b13_01_00376d4c_tmp3 *object_ptr;
  LocalView_p2r9g_b13_01_00376d4c_tmp4 *item_ptr;
  u32 state;
  u32 value;
  object_ptr = (void *) FUN_003756c4();
  item_ptr = (void *) FUN_003756c4();
  value = item_ptr->u32_a8;
  word = ((u64) value) * 0x4c957f2d;
  offset = (u32) word;
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376d4c_tmp4, item_ptr->ptr_ac);
  state = offset + 1;
  object_ptr->u32_a8 = state;
  GT_STORE_P(object_ptr->voidptr_ac , (void *) ((__INTPTR_TYPE__) (((((u32) (state < offset)) + ((s32) (((u64) word) >> 0x20))) + (value * 0x5851f42d)) + (((s32) ((__INTPTR_TYPE__) item_ptr)) * 0x4c957f2d))));
  object_ptr = (void *) FUN_003756c4();
  return object_ptr->u32_ac & 0x7fffffff;
}
