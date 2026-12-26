/* GT PSP EBOOT 0x001243ac - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_001243ac(Arg0Object_fbc960 *value, u32 value2)
{
  void *aux_ptr;
  void *temp_ptr;
  u32 state;
  LocalView_b04_course_03_001243ac_ptr *object_ptr;
  s32 status;
  u32 result;
  u32 call_result;
  s32 mode;
  s32 flag;
  if (value->s32_1fb8 == 10)
  {
    status = value->s32_1d1c;
    if ((status == 1) || (status == 2))
    {
      aux_ptr = FUN_00112474();
      FUN_001121a0(aux_ptr, 0, 1, 1);
      aux_ptr = FUN_00112474();
      result = 0;
      goto label_1;
    }
    if (status != 3)
    {
      if (status == 4)
      {
        aux_ptr = FUN_00112474();
        FUN_001121a0(aux_ptr, 0, 1, 0);
        aux_ptr = FUN_00112474();
        FUN_001121a0(aux_ptr, 0, 0, 0);
        aux_ptr = FUN_00112474();
        FUN_001121a0(aux_ptr, 0, 2, 0);
        aux_ptr = FUN_00112474();
        FUN_001121a0(aux_ptr, 0, 3, 1);
        status = value->s32_1fb8;
        goto label_2;
      }
      aux_ptr = FUN_00112474();
      FUN_001121a0(aux_ptr, 0, 1, 0);
      aux_ptr = FUN_00112474();
      result = 0;
      call_result = 1;
      goto label_3;
    }
    aux_ptr = FUN_00112474();
    FUN_001121a0(aux_ptr, 0, 1, 0);
    aux_ptr = FUN_00112474();
    FUN_001121a0(aux_ptr, 0, 0, 0);
    aux_ptr = FUN_00112474();
    result = 1;
  }
  else
  {
    aux_ptr = FUN_00112474();
    FUN_001121a0(aux_ptr, 0, 0, 0);
    aux_ptr = FUN_00112474();
    result = 1;
    label_1:
    call_result = 0;

    label_3:
    FUN_6b0d_001121a0(aux_ptr, 0, result, call_result);

    aux_ptr = FUN_00112474();
    result = 0;
  }
  FUN_001121a0(aux_ptr, 0, 2, result);
  aux_ptr = FUN_00112474();
  FUN_001121a0(aux_ptr, 0, 3, 0);
  status = value->s32_1fb8;
  label_2:
  if (status != 3)
  {
    if (status == 0xb)
    {
      status = FUN_73c9_001233b4(value);
      if (status != 0)
      {
        return;
      }
      object_ptr = FUN_91c7_001233d8(value);
      status = GT_LOAD_FN(Vcall_001243ac_1, GT_LOAD_P(Vtable_001243ac_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0x20);
      if (status == 0)
      {
        return;
      }
      FUN_8cdc_001241e4(value, 3);
      return;
    }
    if (status != 0)
    {
      return;
    }
  }

  flag = FUN_73c9_001233b4(value);
  if (flag == 0)
  {
    status = FUN_001235b0(value, value2);
    state = FUN_00123eac(value, value2);
    flag = 0;
    mode = 1;
    if (state != 1)
    {
      flag = FUN_00123e4c(value);
      mode = value->s32_2050;
    }
    if (((status == 1) || (flag == 1)) || (value->u8_2054 != state))
    {
      if (mode == 0)
      {
        FUN_8cdc_001241e4(value, 3);
      }
      else
      {
        FUN_001234c8(value, ((void *) value) + 0x2194);
      }
    }
    value->s8_2054 = (s8) state;
    if (mode == 1)
    {
      temp_ptr = ((void *) value) + 0x2194;
      FUN_00123d14(value, temp_ptr);
      if (status == 1)
      {
        value->u32_219c = value->u32_21a0;
        FUN_422e_001234c8(value, temp_ptr);
        FUN_0011c0cc(value, value2, value->u32_1fb0);
      }
      FUN_736a_00123be4(value, temp_ptr, 0, 0);
      return;
    }
  }
  else
    if ((status != 0) || (value->s32_1fc != 0x22))
  {
    FUN_00123d14(value, ((void *) value) + 0x2184);
    return;
  }
  return;
}
