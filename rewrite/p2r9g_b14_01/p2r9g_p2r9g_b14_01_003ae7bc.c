/* GT PSP EBOOT 0x003ae7bc - leaf helper */
#include "p2r9g_b14_01.h"
void *p2r9g_p2r9g_b14_01_003ae7bc(Arg0Object_9eba0d *object, s32 *object2, void *object3)
{
  Frame_003ae7bc frame;
  LocalView_p2r9g_b14_01_003ae7bc_ptr *object_ptr;
  LocalView_p2r9g_b14_01_003ae7bc_tmp *item_ptr;
  LocalView_p2r9g_b14_01_003ae7bc_ptr2 *node_ptr;
  LocalView_p2r9g_b14_01_003ae7bc_tmp2 *record_ptr;
  void *aux_ptr;
  u32 *temp_ptr;
  if (((void *) object2) == object)
  {
    return object3;
  }
  GT_STORE_P(frame.slot_30 , (void *) GT_LOAD_P(void, object->voidptr_0));
  do
  {
    if (GT_LOAD_P(LocalView_p2r9g_b14_01_003ae7bc_tmp, frame.slot_30) != 0)
    {
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003ae7bc_tmp, frame.slot_30))[4] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003ae7bc_tmp, frame.slot_30))[4] + 1;
    }
    ((u32 (*)(void *)) object3)(&frame.slot_30);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003ae7bc_tmp, frame.slot_30);
    if ((GT_LOAD_P(LocalView_p2r9g_b14_01_003ae7bc_tmp, frame.slot_30) != 0) && ((item_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_01_003ae7bc_tmp, frame.slot_30))[4]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_01_003ae7bc_tmp, frame.slot_30))[4], (void *) (((void *) item_ptr) + (-1))), ((__UINTPTR_TYPE__) (((void *) item_ptr) + (-1))) == 0)))
    {
      temp_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_01_003ae7bc_tmp, frame.slot_30))[3]);
      item_ptr = (void *) FUN_003adf48();
      frame.slot_2c[0] = 4;
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003ae7bc_tmp2, item_ptr->ptr_34);
      if (record_ptr == 0)
      {
        aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_24);
        label_1:
        node_ptr = (void *) FUN_003add0c(aux_ptr, item_ptr->u32_28, frame.slot_2c, gen_code_003adb40);

        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003ae7bc_tmp2, node_ptr->ptr_0);
        GT_STORE_P(item_ptr->ptr_34 , (void *) record_ptr);
      }
      else
        if (record_ptr->s32_10 != 4)
      {
        aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_24);
        goto label_1;
      }
      if (temp_ptr != 0)
      {
        record_ptr->s32_1c = record_ptr->s32_1c + (-1);
        *temp_ptr = record_ptr->u32_c;
        GT_STORE_P(record_ptr->ptr_c , (void *) ((void *) temp_ptr));
      }
      object_ptr->u32_c = 0;
      FUN_003adff0(object_ptr);
      item_ptr = (void *) FUN_003adf48();
      frame.slot_2c[0] = 0x14;
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003ae7bc_tmp2, item_ptr->ptr_34);
      if (record_ptr == 0)
      {
        aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_24);
        label_2:
        node_ptr = (void *) FUN_003add0c(aux_ptr, item_ptr->u32_28, frame.slot_2c, gen_code_003adb40);

        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003ae7bc_tmp2, node_ptr->ptr_0);
        GT_STORE_P(item_ptr->ptr_34 , (void *) record_ptr);
      }
      else
        if (record_ptr->s32_10 != 0x14)
      {
        aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_24);
        goto label_2;
      }
      if (object_ptr != 0)
      {
        record_ptr->s32_1c = record_ptr->s32_1c + (-1);
        object_ptr->u32_0 = record_ptr->u32_c;
        GT_STORE_P(record_ptr->ptr_c , (void *) ((void *) object_ptr));
      }
    }
    object = ((void *) object) + 4;
    if (((void *) object) == object2)
    {
      return object3;
    }
    GT_STORE_P(frame.slot_30 , (void *) GT_LOAD_P(void, object->voidptr_0));
  }
  while (1);
}
