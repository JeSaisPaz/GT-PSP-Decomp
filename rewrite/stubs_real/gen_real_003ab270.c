/* GT PSP EBOOT 0x003ab270 - leaf helper */
#include "stubs_real.h"
void gen_real_003ab270(Arg0Object_466c02 *value, Arg1Object_b42fca *value2)
{
  u8 state;
  void *aux_ptr;
  s32 offset;
  LocalView_real_003ab270_ptr2 *object_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_real_003ab270_ptr2, value->ptr_2c);
  if (object_ptr != 0)
  {
    object_ptr->s32_4 = object_ptr->s32_4 + 1;
  }
  value->u8_c = 1;
  value->u8_e = 0;
  offset = ((s32) value->u32_34) >> 1;
  if ((value->u32_34 & 1) == 0)
  {
    aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_30);
  }
  else
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, value->voidptr_28)) + offset))), GT_LOAD_P(void, value->voidptr_30)));
  }
  ((FnPtr_003ab270_ptr_0) aux_ptr)(value->s32_28 + offset);
  if (value2->s32_a8 == 0)
  {
    if (value->u8_d != '\0')
      goto label_1;
    state = value->u8_e;
  }
  else
  {
    state = value->u8_e;
  }
  if (state == '\0')
  {
    GT_LOAD_FN(Vcall_003ab270_1, GT_LOAD_P(Vtable_003ab270_obj1, ((LocalView_real_003ab270_obj1 *) GT_LOAD_P(void, value->voidptr_8))->ptr_0)->ptr_c)(GT_LOAD_P(void, value->voidptr_8), 0);
    FUN_002bc5f4(value);
    value->u32_8 = 0;
  }
  label_1:
  if ((object_ptr != 0) && ((offset = object_ptr->s32_4, object_ptr->s32_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_003ab270_2, GT_LOAD_P(Vtable_003ab270_ptr2, object_ptr->ptr_0)->ptr_8)(object_ptr);
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_003ab270_2, GT_LOAD_P(Vtable_003ab270_ptr2, object_ptr->ptr_0)->ptr_c)(object_ptr);
      return;
    }
  }

  return;
}
