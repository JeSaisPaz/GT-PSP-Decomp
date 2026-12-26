/* GT PSP EBOOT 0x00386f08 - leaf helper */
#include "p2r9g_b14_00.h"
Arg2Object_33bb2a *p2r9g_p2r9g_b14_00_00386f08(Arg0Object_b40f93 *object, u32 *object2, Arg2Object_33bb2a *object3)
{
  Frame_00386f08 frame;
  void *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  u32 result;
  s32 offset;
  while (((void *) object2) != object)
  {
    if (object3 != 0)
    {
      temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
      object3->u32_4 = object->u32_4;
      GT_STORE_P(object3->ptr_0 , (void *) temp_ptr);
      call_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
      offset = object->u32_c;
      object3->u32_8 = 0;
      aux_ptr = (void *) ((__INTPTR_TYPE__) (((u32) (offset - ((s32) ((__INTPTR_TYPE__) call_ptr)))) & 0xfffffffe));
      object3->u32_c = 0;
      object3->u32_10 = 0;
      call_ptr = (void *) FUN_00257c20(aux_ptr, 4);
      GT_STORE_P(object3->ptr_8 , (void *) call_ptr);
      GT_STORE_P(object3->ptr_c , (void *) call_ptr);
      temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
      result = object->u32_c;
      GT_STORE_P(object3->ptr_10 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) call_ptr) + (u32) (__UINTPTR_TYPE__) aux_ptr))));
      temp_ptr = (void *) FUN_00386654(temp_ptr, result, call_ptr, frame.slot_30);
      GT_STORE_P(object3->ptr_c , (void *) temp_ptr);
    }
    object3 = ((void *) object3) + 0x18;
    object = ((void *) object) + 0x18;
  }

  return object3;
}
