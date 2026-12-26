/* GT PSP EBOOT 0x0033e35c - leaf helper */
#include "p2r9s_b12_01.h"
u32 p2r9s_p2r9s_b12_01_0033e35c(Arg0Object_bb8417 *object, Arg1Object_c8694f *object2)
{
  Frame_0033e35c frame;
  u16 state;
  s32 status;
  LocalView_p2r9s_b12_01_0033e35c_ptr *object_ptr;
  s32 *aux_ptr;
  s32 *temp_ptr;
  if (object->u8_ad == '\0')
  {
    temp_ptr = ((void *) object) + 0x12c;
    FUN_003304e0(temp_ptr);
    FUN_003044a8(object);
    FUN_0033bf98(object);
    state = object2->u16_2;
    if (state == 0)
    {
      state = 0x20;
    }
    object->s16_934 = state;
    aux_ptr = ((void *) object) + 0xcc;
    if (GT_LOAD_P(void, object->voidptr_b0) != 0)
    {
      GT_LOAD_FN(Vcall_0033e35c_1, GT_LOAD_P(Vtable_0033e35c_obj1, ((LocalView_p2r9s_b12_01_0033e35c_obj1 *) GT_LOAD_P(void, object->voidptr_b0))->ptr_0)->ptr_0)(((LocalView_p2r9s_b12_01_0033e35c_obj1 *) GT_LOAD_P(void, object->voidptr_b0)));
      FUN_00328e7c(aux_ptr, object->s32_b0);
      object->s32_b0 = 0;
    }
    FUN_0033c4c8(object);
    GT_STORE_P(object->ptr_c8 , (void *) (((void *) object) + 0xce0));
    FUN_003288a0(aux_ptr, ((void *) object) + 0xce0, 0x20000);
    status = FUN_00328b18(aux_ptr, 0x648, 0x10);
    if (status != 0)
    {
      thunk_FUN_0033a8b4(status);
    }
    object->s32_930 = status;
    object_ptr = (void *) FUN_c9b8_00328b18(aux_ptr, 0x4950, 0x10);
    if (object_ptr != 0)
    {
      FUN_00343588(object_ptr);
    }
    GT_STORE_P(object->ptr_b0 , (void *) ((void *) object_ptr));
    status = GT_LOAD_FN(Vcall_0033e35c_5, GT_LOAD_P(Vtable_0033e35c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, aux_ptr);
    if (status == 0)
    {
      status = GT_LOAD_P(Vtable_0033e35c_object, object->ptr_0);
    }
    else
    {
      GT_LOAD_FN(Vcall_0033e35c_2, GT_LOAD_P(Vtable_0033e35c_obj1, ((LocalView_p2r9s_b12_01_0033e35c_obj1 *) GT_LOAD_P(void, object->voidptr_b0))->ptr_0)->ptr_28)(GT_LOAD_P(void, object->voidptr_b0), (u8) object2->u8_10);
      GT_LOAD_FN(Vcall_0033e35c_2, GT_LOAD_P(Vtable_0033e35c_obj1, ((LocalView_p2r9s_b12_01_0033e35c_obj1 *) GT_LOAD_P(void, object->voidptr_b0))->ptr_0)->ptr_30)(GT_LOAD_P(void, object->voidptr_b0), object2->u8_11);
      object->s32_98c = object2->s32_8;
      object->s32_988 = object2->s32_14;
      FUN_0033c080(object);
      status = GT_LOAD_FN(Vcall_0033e35c_3, GT_LOAD_P(Vtable_0033e35c_obj1, ((LocalView_p2r9s_b12_01_0033e35c_obj1 *) GT_LOAD_P(void, object->voidptr_b0))->ptr_0)->ptr_5c)(GT_LOAD_P(void, object->voidptr_b0), 0x4e9d);
      if (status == 0)
      {
        status = GT_LOAD_P(Vtable_0033e35c_object, object->ptr_0);
      }
      else
        if (((s16) object->u16_b4) == 0)
      {
        if (object2->u16_0 == 0)
        {
          object->u16_b4 = 20000;
        }
        else
        {
          object->u16_b4 = object2->u16_0;
        }
        FUN_0033ba98(frame.slot_40);
        status = GT_LOAD_FN(Vcall_0033e35c_4, GT_LOAD_P(Vtable_0033e35c_obj1, ((LocalView_p2r9s_b12_01_0033e35c_obj1 *) GT_LOAD_P(void, object->voidptr_b0))->ptr_0)->ptr_40)(GT_LOAD_P(void, object->voidptr_b0), (s16) object->u16_b4, frame.slot_40);
        if (status != 0)
        {
          FUN_00332018(((void *) object) + 0x990, 0, 0x348);
          FUN_0033b7cc(((void *) object) + 0xbb8, frame.slot_40);
          object->u8_ad = 1;
          FUN_0033057c(temp_ptr);
          return 1;
        }
        status = GT_LOAD_P(Vtable_0033e35c_object, object->ptr_0);
      }
      else
      {
        status = GT_LOAD_P(Vtable_0033e35c_object, object->ptr_0);
      }
    }
    GT_LOAD_FN(Vcall_0033e35c_6, GT_LOAD_P(Vtable_0033e35c_object, object->ptr_0)->ptr_14)(object);
    FUN_0033057c(temp_ptr);
  }
  return 0;
}
