/* GT PSP EBOOT 0x001f4e98 - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001f4e98(Arg0Object_71a8a5 *value, s32 value2, u32 value3)
{
  LocalView_p2r9g_b07_00_001f4e98_tmp *object_ptr;
  LocalView_p2r9g_b07_00_001f4e98_tmp *item_ptr;
  item_ptr = (LocalView_p2r9g_b07_00_001f4e98_tmp *) ((__INTPTR_TYPE__) (value2 * 0x40));
  FUN_001f7570(((u8 *) (((void *) item_ptr) + value->s32_a8)) + 0x30, value3);
  if ((((*((s32 *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) item_ptr)) + ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, value->voidptr_a8))))) + 8)))) == 1) && ((object_ptr = (LocalView_p2r9g_b07_00_001f4e98_tmp *) (((u8 *) GT_LOAD_P(void, value->voidptr_a8)) + ((value2 + (-1)) * 0x40)), (-1) < (value2 + (-1))))) && (object_ptr->s32_8 == 0))
  {
    FUN_001f7570(((void *) object_ptr) + 0x30, value3);
  }
  object_ptr = (void *) GT_LOAD_P(void, value->voidptr_a8);
  if ((((*((s32 *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) item_ptr)) + ((u32) ((__UINTPTR_TYPE__) object_ptr)))) + 8)))) == 0) && ((item_ptr = ((void *) object_ptr) + ((value2 + 1) * 0x40), (value2 + 1) < ((GT_LOAD_P(u8, value->ptr_ac) - ((u8 *) object_ptr)) >> 6)))) && (item_ptr->s32_8 == 1))
  {
    FUN_001f7570(((void *) item_ptr) + 0x30, value3);
    return;
  }
  return;
}
