/* GT PSP EBOOT 0x00386a60 - leaf helper */
#include "p2r9g_b14_00.h"
void p2r9g_p2r9g_b14_00_00386a60(Arg0Object_570097 *object, s32 value2, Arg2Object_c888d2 *object3)
{
  Frame_00386a60 frame;
  void *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  u32 result;
  s32 offset;
  s32 delta;
  if (value2 != 0)
  {
    delta = 0;
    do
    {
      delta = delta + 1;
      if (object != 0)
      {
        call_ptr = (void *) GT_LOAD_P(void, object3->voidptr_4);
        object->u32_0 = object3->u32_0;
        GT_STORE_P(object->ptr_4 , (void *) call_ptr);
        offset = object3->u32_c;
        temp_ptr = (void *) GT_LOAD_P(void, object3->voidptr_8);
        object->u32_c = 0;
        aux_ptr = (void *) ((__INTPTR_TYPE__) (((u32) (offset - ((s32) ((__INTPTR_TYPE__) temp_ptr)))) & 0xfffffffe));
        object->u32_8 = 0;
        object->u32_10 = 0;
        temp_ptr = (void *) FUN_00257c20(aux_ptr, 4);
        GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
        GT_STORE_P(object->ptr_c , (void *) temp_ptr);
        call_ptr = (void *) GT_LOAD_P(void, object3->voidptr_8);
        result = object3->u32_c;
        GT_STORE_P(object->ptr_10 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) temp_ptr) + (u32) (__UINTPTR_TYPE__) aux_ptr))));
        call_ptr = (void *) FUN_00386654(call_ptr, result, temp_ptr, frame.slot_30);
        GT_STORE_P(object->ptr_c , (void *) call_ptr);
      }
      object = ((void *) object) + 0x18;
    }
    while (delta != value2);
  }
  return;
}
