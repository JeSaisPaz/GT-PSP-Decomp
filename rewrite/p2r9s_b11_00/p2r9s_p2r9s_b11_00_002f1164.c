/* GT PSP EBOOT 0x002f1164 - leaf helper */
#include "p2r9s_b11_00.h"
u32 p2r9s_p2r9s_b11_00_002f1164(Arg0Object_e794cc *object, s32 value2_word)
{
  s8 value2 = (s8) value2_word;
  if (object->u8_426 == '\0')
  {
    if (value2 != '\0')
    {
      FUN_002f6d8c(&object->ptr_1a8, 0x1e0, 0x110, 3, 0, 0);
      FUN_002f6d8c(&object->ptr_27c, 0x1e0, 0x110, 3, 0, 0);
      ((u32 (*)(void *)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b11_00_NestedView_002f1164_1, object->ptr_1a8)->voidptr_18))))(&object->ptr_1a8);
      GT_LOAD_FN(Vcall_002f1164_1, GT_LOAD_P(Vtable_002f1164_object, object->ptr_0)->ptr_3c)(object, 0, 0);
      FUN_002f1040(0, 0.0f, GenBitsF32((u32) 0x43f00000), 272.0f, 0, 0.0f, GenBitsF32((u32) 0x3f800000), 1.0f);
      ((u32 (*)(void *)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b11_00_NestedView_002f1164_1, object->ptr_27c)->voidptr_18))))(&object->ptr_27c);
      ((u32 (*)(void *, u32, u32)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b11_00_NestedView_002f1164_3, object->ptr_d4)->voidptr_3c))))(&object->ptr_d4, 0, 0);
      FUN_002f1040(0, 0.0f, GenBitsF32((u32) 0x43f00000), 272.0f, 0, 0.0f, GenBitsF32((u32) 0x3f800000), 1.0f);
    }
  }
  else
    if (value2 == '\0')
  {
    ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b11_00_NestedView_002f1164_1, object->ptr_1a8)->voidptr_14))))(&object->ptr_1a8, gt_ptr_from_u32(value2));
    ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b11_00_NestedView_002f1164_1, object->ptr_27c)->voidptr_14))))((Arg0Object_e794cc *) (((u8 *) object) + 636), gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x27c))));
  }
  FUN_003304e0(gen_arru8_005430c4);
  object->s8_427 = value2;
  return FUN_0033057c(gen_arru8_005430c4);
}
