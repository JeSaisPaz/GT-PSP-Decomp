/* GT PSP EBOOT 0x00112c58 - leaf helper */
#include "b04_course_r2_00.h"
LocalView_b04_course_r2_00_00112c58_ptr3 *gen_b04_course_r2_00_00112c58(Arg0Object_b5fa04 *value, Arg1Object_f4baa4 *object2)
{
  u8 result;
  s32 state;
  s32 *aux_ptr;
  s32 *temp_ptr;
  LocalView_b04_course_r2_00_00112c58_ptr3 *object_ptr;
  s32 *call_ptr;
  object_ptr = 0;
  if (object2 != 0)
  {
    state = GT_LOAD_FN(Vcall_00112c58_1, GT_LOAD_P(Vtable_00112c58_object2, object2->ptr_0)->ptr_24)(object2, object2);
    temp_ptr = GT_LOAD_P(void, value->voidptr_10);
    aux_ptr = GT_LOAD_P(void, value->voidptr_c);
    call_ptr = 0;
    while (object_ptr = (void *) aux_ptr, state != object_ptr->s32_c)
    {
      if (((void *) temp_ptr) == object_ptr)
      {
        result = value->u8_19;
        label_1:
        FUN_00112ac0(object_ptr, object2, result);

        temp_ptr = GT_LOAD_P(void, value->voidptr_10);
        break;
      }
      if (GT_LOAD_P(void, object_ptr->voidptr_0) == 0)
      {
        result = value->u8_19;
        goto label_1;
      }
      aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_0);
      call_ptr = (void *) object_ptr;
    }

    if (((void *) temp_ptr) == object_ptr)
    {
      value->s32_10 = object_ptr->s32_0;
      aux_ptr = GT_LOAD_P(void, value->voidptr_14);
    }
    else
    {
      aux_ptr = GT_LOAD_P(void, value->voidptr_14);
    }
    if (((void *) aux_ptr) == object_ptr)
    {
      value->s32_14 = object_ptr->s32_0;
    }
    if (call_ptr == 0)
    {
      object_ptr->s32_c = state;
    }
    else
    {
      *call_ptr = object_ptr->s32_0;
      object_ptr->s32_0 = value->s32_c;
      GT_STORE_P(value->ptr_c , (void *) object_ptr);
      object_ptr->s32_c = state;
    }
  }
  return object_ptr;
}
