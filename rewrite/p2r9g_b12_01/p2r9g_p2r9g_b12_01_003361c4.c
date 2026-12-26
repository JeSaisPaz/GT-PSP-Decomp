/* GT PSP EBOOT 0x003361c4 - leaf helper */
#include "p2r9g_b12_01.h"
Arg0Object_f4e7f9 *p2r9g_p2r9g_b12_01_003361c4(Arg0Object_f4e7f9 *object, u32 value2, s32 *object3)
{
  Frame_003361c4 frame;
  LocalView_p2r9g_b12_01_003361c4_ptr *object_ptr;
  u8 *aux_ptr;
  GT_PTR32(u8) *slot_ptr GT_SLOT_INIT;
  fn_str_closed_brace_is_expected_3a08_00335b80(object, value2, object3);
  if (GT_LOAD_P(LocalView_p2r9g_b12_01_003361c4_ptr, object->ptr_4) == 0)
  {
    if ((*object3) != 0xe)
    {
      frame.slot_34 = 0;
      GT_STORE_P(frame.slot_38 , (void *) gen_tbl_004d6908);
      frame.slot_3c = 0;
      GT_STORE_P(frame.slot_40 , (void *) gen_tbl_004d6908);
      object_ptr = (void *) FUN_0035e344(0x24);
      FUN_00334c78(object_ptr, 5, &frame.slot_38, &frame.slot_40);
      if (object_ptr != 0)
      {
        GT_STORE_P(object_ptr->ptr_4 , (void *) (GT_LOAD_P(void, object_ptr->voidptr_4) + 1));
      }
      GT_STORE_P(frame.slot_30 , (void *) gen_tbl_004d6908);
      GT_STORE_P(frame.slot_2c , (void *) object_ptr);
      if (((void *) object) != (&frame.slot_30))
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_003361c4_ptr, object->ptr_4);
        if ((object_ptr != 0) && ((aux_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4), GT_STORE_P(object_ptr->ptr_4 , (void *) (aux_ptr + (-1))), ((__UINTPTR_TYPE__) (((void *) aux_ptr) + (-1))) == 0)))
        {
          GT_LOAD_FN(Vcall_003361c4_1, GT_LOAD_P(Vtable_003361c4_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
        }
        GT_STORE_P(object->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_003361c4_ptr, frame.slot_2c));
        if (GT_LOAD_P(LocalView_p2r9g_b12_01_003361c4_ptr, frame.slot_2c) != 0)
        {
          ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_01_003361c4_ptr, frame.slot_2c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_01_003361c4_ptr, frame.slot_2c))[1] + 1;
        }
      }
      FUN_0044cccc(&frame.slot_30, 0, 0, 0.0f);
      FUN_0044cccc(&frame.slot_40, 0, 0, 0.0f);
      FUN_0044cccc(&frame.slot_38, 0, 0, 0.0f);
    }
  }
  else
  {
    p2r9g_p2r9g_b12_01_003361c4((void *) frame.slot_50, value2, object3);
    FUN_003355ac(&slot_ptr, value2, object, frame.slot_50);
    if (((void *) object) != (&slot_ptr))
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_003361c4_ptr, object->ptr_4);
      if ((object_ptr != 0) && ((aux_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4), GT_STORE_P(object_ptr->ptr_4 , (void *) (aux_ptr + (-1))), ((__UINTPTR_TYPE__) (((void *) aux_ptr) + (-1))) == 0)))
      {
        GT_LOAD_FN(Vcall_003361c4_1, GT_LOAD_P(Vtable_003361c4_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
      }
      GT_STORE_P(object->ptr_4 , (void *) GT_LOAD_P(GT_PTR32(u8), frame.slot_44));
      if (GT_LOAD_P(GT_PTR32(u8), frame.slot_44) != 0)
      {
        GT_STORE_P(GT_LOAD_P(GT_PTR32(u8), frame.slot_44)[1], (void *) ((void *) (((u8 *) GT_LOAD_P(u8, GT_LOAD_P(GT_PTR32(u8), frame.slot_44)[1])) + 1)));
      }
    }
    FUN_0044cccc(&slot_ptr, 0, 0, 0.0f);
    FUN_0044cccc(frame.slot_50, 0, 0, 0.0f);
  }
  return object;
}
