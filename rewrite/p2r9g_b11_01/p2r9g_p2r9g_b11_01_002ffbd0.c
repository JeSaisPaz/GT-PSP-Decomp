/* GT PSP EBOOT 0x002ffbd0 - leaf helper */
#include "p2r9g_b11_01.h"
void *p2r9g_p2r9g_b11_01_002ffbd0(Arg0Object_2810a8 *object, void *object2, void *object3, void *object4, void *object5, void *object6, u32 value7, u32 value8, u32 value9, u32 value10, u32 value11)
{
  Frame_002ffbd0 frame;
  void *aux_ptr;
  LocalView_p2r9g_b11_01_002ffbd0_ptr *object_ptr;
  void *temp_ptr;
  void *call_ptr;
  void *data_ptr;
  temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002ffbd0_ptr, object->ptr_0);
  FUN_002fc29c(frame.slot_100, object2, object3, object4, object5, object6, (u8) value7, (u8) value8, (u8) value9, value10, (u8) value11);
  aux_ptr = (void *) FUN_002fe938(temp_ptr, frame.slot_100);
  data_ptr = (void *) ((__INTPTR_TYPE__) (-1));
  if (aux_ptr != 0)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002ffbd0_ptr, object->ptr_0);
    if (GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002ffbd0_1, object_ptr->ptr_38) != GT_LOAD_P(void, object_ptr->voidptr_3c))
    {
      FUN_002f9748(aux_ptr, GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002ffbd0_1, object_ptr->ptr_38)->voidptr_0));
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002ffbd0_ptr, object->ptr_0);
    }
    data_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((u32) (((u32) (((s32) (((s32) ((__INTPTR_TYPE__) aux_ptr)) - object_ptr->s32_0)) >> 4))) * 0xeeeeeeefu))));
  }
  return data_ptr;
}
