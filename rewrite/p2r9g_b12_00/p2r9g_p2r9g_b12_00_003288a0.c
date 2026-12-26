/* GT PSP EBOOT 0x003288a0 - leaf helper */
#include "p2r9g_b12_00.h"
void *p2r9g_p2r9g_b12_00_003288a0(Arg0Object_92e632 *value, s32 value2, s32 value3)
{
  u32 *aux_ptr;
  LocalView_p2r9g_b12_00_003288a0_tmp *object_ptr;
  s32 offset;
  void *temp_ptr;
  s32 result;
  aux_ptr = (u32 *) ((__INTPTR_TYPE__) ((value2 + 0xfU) & 0xfffffff0));
  offset = 0;
  temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_003288a0_1, value->ptr_4);
  value->u32_8 = ((s32) ((__INTPTR_TYPE__) aux_ptr)) + ((value3 - (((s32) ((__INTPTR_TYPE__) aux_ptr)) - value2)) & 0xfffffff0U);
  GT_STORE_P(value->ptr_c , (void *) aux_ptr);
  GT_STORE_P(value->ptr_4 , (void *) aux_ptr);
  object_ptr = (void *) value;
  do
  {
    offset = offset + 1;
    object_ptr->u32_10 = 0;
    object_ptr = ((void *) object_ptr) + 4;
  }
  while (offset != 0x10);
  GT_STORE_P(value->ptr_50 , (void *) aux_ptr);
  value->u32_54 = 0xffffffff;
  result = FUN_003284a4(value, (value3 - (((s32) ((__INTPTR_TYPE__) aux_ptr)) - value2)) & 0xfffffff0U);
  GT_STORE_P(*((GT_PTR32(u32) *) (((u8 *) (((void *) value) + (result * 4))) + 0x10)), aux_ptr);
  *aux_ptr = 0;
  GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_003288a0_1, value->ptr_4)->u32_4 = value->u32_8;
  GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_003288a0_1, value->ptr_4)->u32_8 = 0;
  GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_003288a0_1, value->ptr_4)->u32_c = 0;
  return temp_ptr;
}
