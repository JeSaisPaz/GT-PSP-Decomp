/* GT PSP EBOOT 0x003f2e48 - leaf helper */
#include "p2r9g_b15_00.h"
LocalView_p2r9g_b15_00_003f2e48_tmp2 *p2r9g_p2r9g_b15_00_003f2e48(Arg0Object_5c4f79 *value, s32 value2, Arg2Object_62d8de *value3, Arg3Object_738ad0 *object4)
{
  Frame_003f2e48 frame;
  u32 *aux_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b15_00_003f2e48_tmp2 *object_ptr;
  u32 offset;
  void *call_ptr;
  
  u32 result;
  if ((value2 == 0) && ((result = 0, ((void *) value3) != (((void *) value) + 4))))
  {
    offset = *((u32 *) (GT_LOAD_P(u8, object4->ptr_0) + (-0xc)));
    frame.slot_30 = offset;
    call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, value3->ptr_10) + (-0xc))));
    aux_ptr = (void *) frame.slot_2c;
    if (offset <= ((u32) ((__UINTPTR_TYPE__) call_ptr)))
    {
      aux_ptr = &frame.slot_30;
    }
    GT_STORE_P(((GT_PTR32(void) *) frame.slot_2c)[0], (void *) call_ptr);
    temp_ptr = gt_ptr_from_u32((u32) FUN_00332170(GT_LOAD_P(u8, object4->ptr_0), GT_LOAD_P(u8, value3->ptr_10), *aux_ptr));
    object_ptr = (LocalView_p2r9g_b15_00_003f2e48_tmp2 *) ((__INTPTR_TYPE__) (offset - ((s32) ((__INTPTR_TYPE__) call_ptr))));
    if (temp_ptr != 0)
    {
      object_ptr = temp_ptr;
    }
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) object_ptr)))
      goto label_1;
  }
  result = 1;
  label_1:
  object_ptr = (void *) FUN_00257c20(0x18, 4);

  if (((__UINTPTR_TYPE__) (((void *) object_ptr) + 0x10)) != 0)
  {
    FUN_00384f44(((void *) object_ptr) + 0x10, object4);
    temp_ptr = (void *) GT_LOAD_P(void, object4->voidptr_4);
    GT_STORE_P(object_ptr->ptr_14 , (void *) temp_ptr);
    if (temp_ptr != 0)
    {
      FUN_00257a08(temp_ptr);
    }
  }
  FUN_0035b2b8(result, object_ptr, value3, ((void *) value) + 4);
  value->s32_14 = value->s32_14 + 1;
  return object_ptr;
}
