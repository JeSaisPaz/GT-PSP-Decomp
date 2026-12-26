/* GT PSP EBOOT 0x002ceb50 - leaf helper */
#include "p2r9g_b11_00.h"
u32 p2r9g_p2r9g_b11_00_002ceb50(float value, Arg1Object_0d67a0 *value2)
{
  s8 state;
  s16 status;
  LocalView_p2r9g_b11_00_002ceb50_tmp *object_ptr;
  void *aux_ptr;
  LocalView_p2r9g_b11_00_002ceb50_ptr *item_ptr;
  LocalView_p2r9g_b11_00_002ceb50_ptr2 *node_ptr;
  float value_f;
  float scale_f;
  u8 *value2_bytes = (u8 *) value2;
  FUN_003304e0(((void *) value2) + 0x40b0);
  if (value2->s8_279 != '\0')
  {
    value2->u8_279 = 0;
    status = value2->s16_2aa;
    while ((-1) < status)
    {
      object_ptr = (LocalView_p2r9g_b11_00_002ceb50_tmp *) (((u8 *) (((void *) value2) + 0x2a4)) + (status * 0x7c));
      node_ptr = ((void *) object_ptr) + 0xc;
      if (node_ptr == 0)
        break;
      GT_LOAD_FN(Vcall_002ceb50_1, GT_LOAD_P(Vtable_002ceb50_ptr2, node_ptr->ptr_0)->ptr_58)(node_ptr);
      status = object_ptr->s16_1a;
    }

  }
  FUN_002cd040(((void *) value2) + 0x1d0);
  state = value2->s8_249;
  value2->u8_249 = 0;
  FUN_002ce204(value2);
  value_f = 1.0f;
  if (value2->s8_278 == '\0')
  {
    value_f = 0.0f;
  }
  node_ptr = (void *) (&value2->u32_29c);
  scale_f = 0.0f;
  FUN_002ce438(value, GenMulF(value_f, value2->f32_240), value2, 0);
  aux_ptr = (void *) FUN_002d2ebc(value2->u32_29c);
  thunk_FUN_002b5cb0(value2->u32_29c);
  for (object_ptr = (void *) FUN_00326868(aux_ptr, 0); (-1) < ((s32) ((__INTPTR_TYPE__) object_ptr)); object_ptr = (void *) FUN_f7b7_00326868(aux_ptr, ((void *) object_ptr) + 1))
  {
    item_ptr = (void *) FUN_00439cc4((void *) ((__INTPTR_TYPE__) (node_ptr->s32_0 + 8)), object_ptr);
    FUN_002ce8a8(value2, item_ptr);
    if (item_ptr->s8_21 == '\0')
    {
      value_f = (float) GT_LOAD_FN(Vcall_002ceb50_2, GT_LOAD_P(Vtable_002ceb50_ptr, item_ptr->ptr_0)->ptr_10)(item_ptr);
      scale_f = GenAddF(scale_f, GenMulF(value_f, value_f));
    }
  }

  value2->f32_26c = GenSqrtF(scale_f);
  if (state != '\0')
  {
    FUN_002cd1c4((Arg1Object_0d67a0 *) (value2_bytes + 0x27c));
  }
  value2->f32_27c = value2->f32_26c;
  FUN_002cd374(value, (Arg1Object_0d67a0 *) (value2_bytes + 0x27c));
  FUN_002d265c(GenMulF(value2->f32_280, value2->f32_264), GT_LOAD_P(void, node_ptr->voidptr_0));
  thunk_FUN_1eba_002d1ed0((void *) ((__INTPTR_TYPE__) node_ptr->s32_0));
  FUN_002ce108(value2);
  return FUN_0033057c((Arg1Object_0d67a0 *) (value2_bytes + 0x40b0));
}
