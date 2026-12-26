/* GT PSP EBOOT 0x00340f40 - leaf helper */
#include "p2r9g_b13_00.h"
u32 p2r9g_p2r9g_b13_00_00340f40(Arg0Object_14cdee *object, u32 value2, u32 value3)
{
  Frame_00340f40 frame;
  LocalView_p2r9g_b13_00_00340f40_tmp *object_ptr;
  u32 word;
  s32 *aux_ptr;
  u64 id;
  aux_ptr = ((void *) object) + 0x12c;
  object->s32_bc = 0;
  object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00340f40_1, GT_LOAD_P(Vtable_00340f40_object, object->ptr_0)->ptr_a0)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3)));
  if (object_ptr == 0)
  {
    frame.slot_20 = 0;
    frame.slot_1c = 0;
    GenStoreLE(&frame.slot_18, 0, 4, (u64) 0);
    GenStoreLE(&frame.slot_18, 4, 4, (u64) 0);
    FUN_003304e0(aux_ptr);
    frame.slot_18 = GT_LOAD_FN(Vcall_00340f40_1, GT_LOAD_P(Vtable_00340f40_obj1, ((LocalView_p2r9g_b13_00_00340f40_obj1 *) GT_LOAD_P(void, object->voidptr_b0))->ptr_0)->ptr_1c)(((LocalView_p2r9g_b13_00_00340f40_obj1 *) GT_LOAD_P(void, object->voidptr_b0)), 0, 0);
    FUN_0033057c(aux_ptr);
    object_ptr = (void *) FUN_c28b_0033e9d0(object, 3, &frame.slot_20, 0x10, 1);
    word = 1;
    if (object_ptr == 0)
    {
      object->s32_bc = -1;
      word = 0;
    }
  }
  else
  {
    FUN_003304e0(aux_ptr);
    id = GT_LOAD_FN(Vcall_00340f40_2, GT_LOAD_P(Vtable_00340f40_obj1, ((LocalView_p2r9g_b13_00_00340f40_obj1 *) GT_LOAD_P(void, object->voidptr_b0))->ptr_0)->ptr_3c)(((LocalView_p2r9g_b13_00_00340f40_obj1 *) GT_LOAD_P(void, object->voidptr_b0)));
    object_ptr = (void *) FUN_0033b098(((void *) object) + 0x8dc, 0, (s32) id, (s32) (id >> 32));
    if (object_ptr == 0)
    {
      FUN_0033057c(aux_ptr);
      word = 0;
      object->s32_bc = -1;
    }
    else
    {
      object_ptr->u8_5 = (u8) ((__UINTPTR_TYPE__) ((void *) ((void *) ((__INTPTR_TYPE__) 1))));
      FUN_0033057c(aux_ptr);
      word = 1;
      object->u8_b9 = 1;
    }
  }
  return word;
}
