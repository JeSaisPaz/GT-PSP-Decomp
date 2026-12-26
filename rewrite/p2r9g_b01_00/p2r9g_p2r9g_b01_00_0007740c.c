/* GT PSP EBOOT 0x0007740c - leaf helper */
#include "p2r9g_b01_00.h"
void p2r9g_p2r9g_b01_00_0007740c(s32 value, s32 value2, s32 value3)
{
  Frame_0007740c frame;
  LocalView_p2r9g_b01_00_0007740c_ptr *object_ptr;
  void *cursor;
  FUN_00396b4c(&frame.slot_58);
  FUN_00396958(value + 0x10, &frame.slot_58);
  FUN_0038ad98(frame.slot_4c);
  FUN_5f3d_0038be44(frame.slot_58, frame.slot_54, frame.slot_af);
  if (frame.slot_58 != 0)
  {
    FUN_00331254(frame.slot_58);
  }
  frame.slot_30 = FUN_0a4d_0015e6c8(value);
  frame.slot_a4 = ((s32) frame.slot_30) - value2;
  frame.slot_a0 = ((s32) (((u64) frame.slot_30) >> 0x20)) - value3;
  frame.slot_74 = 0;
  GT_STORE_P(frame.slot_70 , 0);
  GT_STORE_P(frame.slot_6c , 0);
  frame.slot_68 = 0;
  GT_STORE_P(frame.slot_64 , 0);
  frame.slot_60 = 0;
  GT_STORE_P(frame.slot_5c , 0);
  frame.slot_9c = frame.slot_30;
  or_reserve_5_56a5_0038c4d8(&frame.slot_74, 1);
  FUN_bd5f_0015eac0(&frame.slot_84, value, &frame.slot_a4);
  if (((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_0007740c_1, frame.slot_70)) == GT_LOAD_P(u32, frame.slot_6c))
  {
    fn_str_vector_m_insert_aux_0038b81c(&frame.slot_74, GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_0007740c_1, frame.slot_70), &frame.slot_84);
  }
  else
  {
    if (GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_0007740c_1, frame.slot_70) != 0)
    {
      GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_0007740c_1, frame.slot_70)->u32_0 = frame.slot_84;
      GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_0007740c_1, frame.slot_70)->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_0007740c_2, frame.slot_80));
      if (GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_0007740c_2, frame.slot_80) != 0)
      {
        GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_0007740c_2, frame.slot_80)->s32_4 = GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_0007740c_2, frame.slot_80)->s32_4 + 1;
      }
      GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_0007740c_1, frame.slot_70)->ptr_8 , (void *) GT_LOAD_P(void, frame.slot_7c));
      GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_0007740c_1, frame.slot_70)->ptr_c , (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_0007740c_2, frame.slot_78));
      if (GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_0007740c_2, frame.slot_78) != 0)
      {
        GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_0007740c_2, frame.slot_78)->s32_4 = GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_0007740c_2, frame.slot_78)->s32_4 + 1;
      }
    }
    GT_STORE_P(frame.slot_70 , (LocalView_p2r9g_b01_00_NestedView_0007740c_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_0007740c_1, frame.slot_70)) + 16));
  }
  FUN_0038ad98(&frame.slot_84);
  frame.slot_ac = FUN_0a4d_0015e6c8(value);
  frame.slot_30 = frame.slot_ac;
  FUN_00cf_0015eac0(&frame.slot_94, value, &frame.slot_ac);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_0007740c_ptr, frame.slot_64);
  frame.slot_68 = frame.slot_94;
  if (((void *) GT_LOAD_P(s32, frame.slot_90)) != GT_LOAD_P(LocalView_p2r9g_b01_00_0007740c_ptr, frame.slot_64))
  {
    if (GT_LOAD_P(s32, frame.slot_90) != 0)
    {
      GT_LOAD_P(s32, frame.slot_90)[1] = (s32) ((__UINTPTR_TYPE__) ((void *) ((void *) (((u8 *) ((__INTPTR_TYPE__) GT_LOAD_P(s32, frame.slot_90)[1])) + 1))));
    }
    if (GT_LOAD_P(LocalView_p2r9g_b01_00_0007740c_ptr, frame.slot_64) == 0)
    {
      label_1:
      GT_STORE_P(frame.slot_64 , (void *) GT_LOAD_P(s32, frame.slot_90));

    }
    else
    {
      cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b01_00_0007740c_ptr, frame.slot_64))[1]);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b01_00_0007740c_ptr, frame.slot_64))[1], (void *) (cursor + (-1)));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_0007740c_1, GT_LOAD_P(Vtable_0007740c_obj1, ((LocalView_p2r9g_b01_00_0007740c_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_0007740c_ptr, frame.slot_64))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b01_00_0007740c_ptr, frame.slot_64));
        cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
        GT_STORE_P(object_ptr->ptr_8 , (void *) (cursor + (-1)));
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_0007740c_1, GT_LOAD_P(Vtable_0007740c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
          goto label_1;
        }
        GT_STORE_P(frame.slot_64 , (void *) GT_LOAD_P(s32, frame.slot_90));
      }
      else
      {
        GT_STORE_P(frame.slot_64 , (void *) GT_LOAD_P(s32, frame.slot_90));
      }
    }
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_0007740c_ptr, frame.slot_5c);
  frame.slot_60 = frame.slot_8c;
  if (((void *) GT_LOAD_P(s32, frame.slot_88)) == GT_LOAD_P(LocalView_p2r9g_b01_00_0007740c_ptr, frame.slot_5c))
    goto label_2;
  if (GT_LOAD_P(s32, frame.slot_88) != 0)
  {
    GT_LOAD_P(s32, frame.slot_88)[1] = (s32) ((__UINTPTR_TYPE__) ((void *) ((void *) (((u8 *) ((__INTPTR_TYPE__) GT_LOAD_P(s32, frame.slot_88)[1])) + 1))));
  }
  if (GT_LOAD_P(LocalView_p2r9g_b01_00_0007740c_ptr, frame.slot_5c) != 0)
  {
    cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b01_00_0007740c_ptr, frame.slot_5c))[1]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b01_00_0007740c_ptr, frame.slot_5c))[1], (void *) (cursor + (-1)));
    if (cursor != ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_STORE_P(frame.slot_5c , (void *) GT_LOAD_P(s32, frame.slot_88));
      goto label_2;
    }
    GT_LOAD_FN(Vcall_0007740c_1, GT_LOAD_P(Vtable_0007740c_obj2, ((LocalView_p2r9g_b01_00_0007740c_obj2 *) GT_LOAD_P(LocalView_p2r9g_b01_00_0007740c_ptr, frame.slot_5c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b01_00_0007740c_ptr, frame.slot_5c));
    cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
    GT_STORE_P(object_ptr->ptr_8 , (void *) (cursor + (-1)));
    if (cursor != ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_STORE_P(frame.slot_5c , (void *) GT_LOAD_P(s32, frame.slot_88));
      goto label_2;
    }
    GT_LOAD_FN(Vcall_0007740c_1, GT_LOAD_P(Vtable_0007740c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
  }
  GT_STORE_P(frame.slot_5c , (void *) GT_LOAD_P(s32, frame.slot_88));
  label_2:
  FUN_73c9_0038ad98(&frame.slot_94);

  FUN_00396958(value + 0x10, &frame.slot_74);
  FUN_0038ad98(&frame.slot_68);
  FUN_0038be44(frame.slot_74, GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_0007740c_1, frame.slot_70), &frame.slot_b0);
  if (frame.slot_74 != 0)
  {
    FUN_00331254(frame.slot_74);
  }
  return;
}
