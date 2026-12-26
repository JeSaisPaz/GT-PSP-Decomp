/* GT PSP EBOOT 0x002e5cd8 - leaf helper */
#include "p2r9s_b11_00.h"
s32 p2r9s_p2r9s_b11_00_002e5cd8(s32 value, u32 value2, s32 value3, s32 value4, s32 value5, u32 value6, u32 value7, s32 value8)
{
  u8 word;
  u8 data_word;
  s32 state;
  s32 field_value;
  FnPtr_002e5cd8_ptr status;
  s32 offset;
  LocalView_p2r9s_b11_00_002e5cd8_ptr2 *object_ptr;
  s32 *aux_ptr;
  u32 result;
  u8 *gen_ptr_0053ca3c_bytes = (u8 *) GT_LOAD_P(void, gen_ptr_0053ca3c);
  if (value8 != 0)
  {
    value5 = 0;
  }
  offset = ((value * 0x20) + value3) * 0x10;
  if (value4 < 0)
  {
    value5 = 0;
  }
  aux_ptr = (s32 *) (((u8 *) gen_arrs32_0053cac4) + offset);
  if (value5 == 0)
  {
    state = FUN_002e5798(aux_ptr, value4);
  }
  else
  {
    state = fn_sgxvo_002e591c(aux_ptr, value4, value5, value6, value7);
  }
  field_value = -1;
  if ((-1) < state)
  {
    object_ptr = (void *) (gen_ptr_0053ca3c_bytes + (state * 0x38));
    state = object_ptr->u32_0 + 1;
    if ((*((s32 *) (((u8 *) gen_arrs32_0053cac8) + offset))) < state)
    {
      state = *aux_ptr;
    }
    *((s32 *) (((u8 *) gen_arrs32_0053cad0) + offset)) = state;
    word = object_ptr->u8_4;
    data_word = word | 1;
    if ((word & 1) != 0)
    {
      status = (FnPtr_002e5cd8_ptr) ((__INTPTR_TYPE__) object_ptr->u32_10);
      if (status == 0)
      {
        data_word = word | 1;
      }
      else
      {
        result = 0xffffffff;
        if (value5 != 0)
        {
          result = FUN_002e5798(aux_ptr, value4);
          status = (FnPtr_002e5cd8_ptr) ((__INTPTR_TYPE__) object_ptr->u32_10);
        }
        (*status)(object_ptr->u32_0, object_ptr->u32_14, (~result) >> 0x1f);
        if ((-1) < ((s32) result))
        {
          object_ptr = (void *) (gen_ptr_0053ca3c_bytes + ((s32) (result * 0x38)));
        }
        data_word = object_ptr->u8_4 | 1;
      }
    }
    object_ptr->u8_4 = data_word;
    object_ptr->u32_28 = 0;
    object_ptr->u32_2c = 0;
    object_ptr->u32_30 = 0;
    object_ptr->u32_34 = 0;
    object_ptr->s16_6 = (s16) value4;
    object_ptr->u32_8 = value5;
    object_ptr->u32_18 = value;
    object_ptr->u16_20 = value2;
    object_ptr->s16_22 = (s16) value8;
    object_ptr->u32_c = 0;
    object_ptr->u32_10 = 0;
    object_ptr->u32_14 = 0;
    field_value = object_ptr->u32_0;
  }
  return field_value;
}
