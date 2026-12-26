/* GT PSP EBOOT 0x003358cc - leaf helper */
#include "p2r9g_b12_00.h"
Arg0Object_29e4db *fn_str_closed_parentheses_is_expect_003358cc(Arg0Object_29e4db *object, Arg1Object_e7a72a *object2, s32 *object3)
{
  Frame_003358cc frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  LocalView_p2r9g_b12_00_003358cc_ptr *object_ptr;
  void *cursor;
  u32 result;
  GT_PTR32(u8) *slot_ptr GT_SLOT_INIT;
  GT_STORE_P(frame.slot_34 , 0);
  GT_STORE_P(frame.slot_38 , (void *) gen_tbl_004d6908);
  if ((*object3) == 0)
  {
    object_ptr = (void *) FUN_0035e344(0x24);
    FUN_00335484(object_ptr, ((void *) object2) + 0xc);
    if (object_ptr != 0)
    {
      object_ptr->s32_4 = object_ptr->s32_4 + 1;
    }
    GT_STORE_P(frame.slot_40 , (void *) gen_tbl_004d6908);
    GT_STORE_P(frame.slot_3c , (void *) object_ptr);
    if ((&frame.slot_38) != (&frame.slot_40))
    {
      if ((GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_34) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_34))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_34))[1], (void *) (cursor + (-1))), ((__UINTPTR_TYPE__) (cursor + (-1))) == 0)))
      {
        GT_LOAD_FN(Vcall_003358cc_1, GT_LOAD_P(Vtable_003358cc_obj1, ((LocalView_p2r9g_b12_00_003358cc_obj1 *) GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_34))->ptr_0)->ptr_4)(((LocalView_p2r9g_b12_00_003358cc_obj1 *) GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_34)));
      }
      GT_STORE_P(frame.slot_34 , (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_3c));
      if (GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_3c) != 0)
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_3c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_3c))[1] + 1;
      }
    }
    FUN_0044cccc(&frame.slot_40);
    cursor = (void *) FUN_00335148(object2);
    *object3 = (s32) ((__INTPTR_TYPE__) cursor);
  }
  else
    if ((*object3) == 2)
  {
    result = FUN_0031ab40(GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_003358cc_1, object2->ptr_0));
    cursor = (void *) FUN_00335148(object2);
    *object3 = (s32) ((__INTPTR_TYPE__) cursor);
    FUN_003356d4(&slot_ptr, object2, object3);
    if ((&frame.slot_38) != (&slot_ptr))
    {
      if ((GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_34) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_34))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_34))[1], (void *) (cursor + (-1))), ((__UINTPTR_TYPE__) (cursor + (-1))) == 0)))
      {
        GT_LOAD_FN(Vcall_003358cc_1, GT_LOAD_P(Vtable_003358cc_obj1, ((LocalView_p2r9g_b12_00_003358cc_obj1 *) GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_34))->ptr_0)->ptr_4)(((LocalView_p2r9g_b12_00_003358cc_obj1 *) GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_34)));
      }
      GT_STORE_P(frame.slot_34 , (void *) GT_LOAD_P(s32, frame.slot_44));
      if (GT_LOAD_P(s32, frame.slot_44) != 0)
      {
        GT_LOAD_P(s32, frame.slot_44)[1] = (s32) ((__UINTPTR_TYPE__) ((void *) ((void *) (((u8 *) ((__INTPTR_TYPE__) GT_LOAD_P(s32, frame.slot_44)[1])) + 1))));
      }
    }
    FUN_0044cccc(&slot_ptr);
    if ((*object3) != 3)
    {
      cursor = (void *) FUN_003348d4(gen_str_004b1600);
      *object3 = (s32) ((__INTPTR_TYPE__) cursor);
      GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d6908);
      GT_STORE_P(object->ptr_4 , 0);
      goto label_1;
    }
    if (GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_003358cc_1, object2->ptr_0)->s8_d != '\0')
    {
      object_ptr = (void *) FUN_0035e344(0x24);
      FUN_00335548(object_ptr, 4, result, &frame.slot_38);
      if (object_ptr != 0)
      {
        object_ptr->s32_4 = object_ptr->s32_4 + 1;
      }
      GT_STORE_P(frame.slot_50 , (void *) gen_tbl_004d6908);
      GT_STORE_P(frame.slot_4c , (void *) object_ptr);
      if ((&frame.slot_38) != (&frame.slot_50))
      {
        if ((GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_34) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_34))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_34))[1], (void *) (cursor + (-1))), ((__UINTPTR_TYPE__) (cursor + (-1))) == 0)))
        {
          GT_LOAD_FN(Vcall_003358cc_1, GT_LOAD_P(Vtable_003358cc_obj1, ((LocalView_p2r9g_b12_00_003358cc_obj1 *) GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_34))->ptr_0)->ptr_4)(((LocalView_p2r9g_b12_00_003358cc_obj1 *) GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_34)));
        }
        GT_STORE_P(frame.slot_34 , (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_4c));
        if (GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_4c) != 0)
        {
          ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_4c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_4c))[1] + 1;
        }
      }
      FUN_0044cccc(&frame.slot_50);
    }
    cursor = (void *) FUN_00335148(object2);
    *object3 = (s32) ((__INTPTR_TYPE__) cursor);
  }
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d68f8);
  GT_STORE_P(object->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_34));
  if (GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_34) != 0)
  {
    ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_34))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_00_003358cc_ptr, frame.slot_34))[1] + 1;
  }
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d6908);
  label_1:
  FUN_0044cccc(&frame.slot_38);

  return object;
}
