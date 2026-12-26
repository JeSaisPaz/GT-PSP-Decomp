/* GT PSP EBOOT 0x003f7b38 - leaf helper */
#include "p2r9g_b15_00.h"
Arg0Object_fbd878 *p2r9g_p2r9g_b15_00_003f7b38(Arg0Object_fbd878 *object, Arg1Object_94781d *object2)
{
  Frame_003f7b38 frame;
  u32 state;
  void *aux_ptr;
  void *temp_ptr;
  s32 offset;
  u32 status;
  u8 *call_ptr;
  void *cursor;
  if (((void *) object2) != object)
  {
    aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
    temp_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
    call_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
    offset = call_ptr - ((u8 *) temp_ptr);
    status = offset >> 2;
    cursor = (void *) ((__INTPTR_TYPE__) (status * 4));
    if (((u32) ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) aux_ptr)) >> 2)) < status)
    {
      aux_ptr = (void *) FUN_9d48_00257c20(cursor, 4);
      FUN_003f4de8(temp_ptr, call_ptr, aux_ptr, &frame.slot_40);
      FUN_6377_003f4b48(object->s32_0, GT_LOAD_P(u8, object->ptr_4), frame.slot_3d);
      temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
      if (temp_ptr != 0)
      {
        thunk_FUN_2d65_00257c54(temp_ptr, ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) temp_ptr)) >> 2) << 2, 4);
      }
      GT_STORE_P(object->ptr_8 , (void *) (((u32) ((__UINTPTR_TYPE__) aux_ptr)) + cursor));
      GT_STORE_P(object->ptr_0 , (void *) aux_ptr);
    }
    else
    {
      state = (GT_LOAD_P(u8, object->ptr_4) - ((u8 *) aux_ptr)) >> 2;
      if (state < status)
      {
        FUN_32b2_00375bac(aux_ptr, temp_ptr, state << 2);
        FUN_994a_fix1665e6_003f4de8(gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object2->voidptr_0)) + (((u32) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(u8, object->ptr_4))) - object->s32_0)) & 0xfffffffcU)), GT_LOAD_P(void, object2->voidptr_4), GT_LOAD_P(u8, object->ptr_4), &frame.slot_3f);
        cursor = (void *) ((__INTPTR_TYPE__) (status << 2));
      }
      else
      {
        FUN_32b2_00375bac(aux_ptr, temp_ptr, offset);
        FUN_b23f_003f51d8((void *) (((u8 *) aux_ptr) + offset), GT_LOAD_P(u8, object->ptr_4), &frame.slot_3e);
        cursor = (void *) ((__INTPTR_TYPE__) (status << 2));
      }
    }
    GT_STORE_P(object->ptr_4 , (void *) (cursor + object->s32_0));
  }
  return object;
}
