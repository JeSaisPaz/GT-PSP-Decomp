/* GT PSP EBOOT 0x00295b64 - leaf helper */
#include "p2_b10_00.h"
void gen_p2_b10_00_00295b64(Arg0Object_8f0993 *object, Arg1Object_890555 *object2, s32 *object3)
{
  Frame_00295b64 frame;
  u32 state;
  s32 status;
  u32 result;
  LocalView_p2_b10_00_00295b64_ptr *object_ptr;
  FnPtr_00295b64_ptr2 word;
  if ((*object3) == 0)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b10_00_00295b64_ptr, object2->ptr_0);
  }
  else
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b10_00_00295b64_ptr, object2->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ae328);
      status = 0;
    }
    else
    {
      status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00295b64_ptr, object_ptr->ptr_0);
    }
    state = GT_LOAD_FN(Vcall_00295b64_3, GT_LOAD_P(Vtable_00295b64_ptr, object_ptr->ptr_0)->ptr_4c)(object_ptr);
    if (state < ((u32) ((object->s32_18 - object->s32_14) >> 2)))
    {
      GT_LOAD_FN(Vcall_00295b64_4, GT_LOAD_P(Vtable_00295b64_object, object->ptr_0)->ptr_84)(frame.slot_30, object, state);
      if ((GT_LOAD_P(LocalView_p2_b10_00_NestedView_00295b64_1, frame.slot_30[0]) != 0) && ((status = GT_LOAD_FN(Vcall_00295b64_1, GT_LOAD_P(Vtable_00295b64_obj1, ((LocalView_p2_b10_00_00295b64_obj1 *) GT_LOAD_P(LocalView_p2_b10_00_NestedView_00295b64_1, frame.slot_30[0]))->ptr_0)->ptr_28)(((LocalView_p2_b10_00_00295b64_obj1 *) GT_LOAD_P(LocalView_p2_b10_00_NestedView_00295b64_1, frame.slot_30[0]))), status != 0)))
      {
        if (GT_LOAD_P(LocalView_p2_b10_00_NestedView_00295b64_1, frame.slot_30[0]) == 0)
        {
          FUN_00257b7c(gen_str_004ae328);
          status = 0;
        }
        else
        {
          status = GT_LOAD_P(LocalView_p2_b10_00_NestedView_00295b64_1, frame.slot_30[0])->u32_0;
        }
        /* the element object (in the branch-likely delay slot) supplies both this and the vtable */
        GT_LOAD_FN(Vcall_00295b64_2, GT_LOAD_P(Vtable_00295b64_obj1, ((LocalView_p2_b10_00_00295b64_obj1 *) GT_LOAD_P(LocalView_p2_b10_00_NestedView_00295b64_1, frame.slot_30[0]))->ptr_0)->ptr_64)(GT_LOAD_P(LocalView_p2_b10_00_NestedView_00295b64_1, frame.slot_30[0]), object3);
        FUN_002579ec(frame.slot_30);
        return;
      }
      FUN_002579ec(frame.slot_30);
      object_ptr = GT_LOAD_P(LocalView_p2_b10_00_00295b64_ptr, object2->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b10_00_00295b64_ptr, object2->ptr_0);
    }
  }
  word = GT_LOAD_FN(FnPtr_00295b64_ptr2, GT_LOAD_P(Vtable_00295b64_object, object->ptr_0)->ptr_88);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ae328);
  }
  result = GT_LOAD_FN(Vcall_00295b64_3, GT_LOAD_P(Vtable_00295b64_ptr, object_ptr->ptr_0)->ptr_4c)(object_ptr);
  (*word)(object, result, object3);
  return;
}
