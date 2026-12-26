/* GT PSP EBOOT 0x00373e28 - leaf helper */
#include "p2r9g_b13_01.h"
void *p2r9g_p2r9g_b13_01_00373e28(Arg0Object_e38eb1 *value)
{
  u16 state;
  LocalView_p2r9g_b13_01_00373e28_tmp *object_ptr;
  FnPtr_00373e28_ptr status;
  void *aux_ptr;
  void *temp_ptr;
  if (value == 0)
  {
    return 0;
  }
  object_ptr = (void *) FUN_003756c4();
  if (object_ptr->s32_38 == 0)
  {
    temp_ptr = (void *) FUN_003756c4();
    FUN_00374430(temp_ptr);
    state = value->u16_c;
  }
  else
  {
    state = value->u16_c;
  }
  if (state == 0)
  {
    return 0;
  }
  temp_ptr = 0;
  if ((state & 8) == 0)
  {
    status = (FnPtr_00373e28_ptr) ((__INTPTR_TYPE__) value->u32_2c);
    if (status == 0)
    {
      state = value->u16_c;
    }
    else
    {
      label_1:
      object_ptr = (void *) ((__INTPTR_TYPE__) (*status)(value->u32_1c));

      if (((s32) ((__UINTPTR_TYPE__) object_ptr)) < 0)
      {
        temp_ptr = (void *) ((__INTPTR_TYPE__) 0xffffffff);
      }
      state = value->u16_c;
    }
  }
  else
  {
    temp_ptr = (void *) FUN_0037407c(value);
    status = (FnPtr_00373e28_ptr) ((__INTPTR_TYPE__) value->u32_2c);
    if (status != 0)
      goto label_1;
    state = value->u16_c;
  }
  if ((state & 0x80) == 0)
  {
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_30);
    if (object_ptr == 0)
    {
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_44);
      goto label_2;
    }
  }
  else
  {
    aux_ptr = (void *) FUN_003756c4();
    FUN_003314a4(aux_ptr, value->u32_10);
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_30);
    value->u32_10 = 0;
    if (object_ptr == 0)
    {
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_44);
      goto label_2;
    }
  }
  if (((void *) object_ptr) == (((void *) value) + 0x40))
  {
    value->u32_30 = 0;
  }
  else
  {
    aux_ptr = (void *) FUN_003756c4();
    FUN_003314a4(aux_ptr, value->u32_30);
    value->u32_30 = 0;
  }
  object_ptr = (void *) GT_LOAD_P(void, value->voidptr_44);
  label_2:
  if (object_ptr == 0)
  {
    value->u16_c = 0;
  }
  else
  {
    aux_ptr = (void *) FUN_003756c4();
    FUN_003314a4(aux_ptr, value->u32_44);
    value->u32_44 = 0;
    value->u16_c = 0;
  }

  return temp_ptr;
}
