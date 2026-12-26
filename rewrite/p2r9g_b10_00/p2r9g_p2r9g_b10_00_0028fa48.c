/* GT PSP EBOOT 0x0028fa48 - leaf helper */
#include "p2r9g_b10_00.h"
s32 p2r9g_p2r9g_b10_00_0028fa48(Arg0Object_00939a *value, s32 value2, s32 value3)
{
  u32 state;
  FnPtr_0028fa48_ptr word;
  u8 *aux_ptr;
  u8 *temp_ptr;
  s32 data_word;
  LocalView_p2r9g_b10_00_0028fa48_ptr4 *object_ptr;
  u32 status;
  s32 offset;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028fa48_ptr4, value->ptr_1c);
  status = value->u32_24;
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ae08c);
  }
  state = GT_LOAD_FN(Vcall_0028fa48_1, GT_LOAD_P(Vtable_0028fa48_ptr4, object_ptr->ptr_0)->ptr_d8)(object_ptr);
  if (status < state)
  {
    offset = 0;
    if (value3 != 0)
    {
      while (1)
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028fa48_ptr4, value->ptr_1c);
        status = value->u32_24;
        if (object_ptr == 0)
        {
          FUN_00257b7c(gen_str_004ae08c);
        }
        state = GT_LOAD_FN(Vcall_0028fa48_1, GT_LOAD_P(Vtable_0028fa48_ptr4, object_ptr->ptr_0)->ptr_d8)(object_ptr);
        if (state <= status)
          break;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028fa48_ptr4, value->ptr_1c);
        if (object_ptr == 0)
        {
          FUN_00257b7c(gen_str_004ae08c);
        }
        word = GT_LOAD_FN(FnPtr_0028fa48_ptr, GT_LOAD_P(Vtable_0028fa48_ptr4, object_ptr->ptr_0)->ptr_dc);
        data_word = value->s32_24;
        value->s32_24 = data_word + 1;
        aux_ptr = (void *) ((__INTPTR_TYPE__) (*word)(object_ptr, data_word));
        temp_ptr = (u8 *) ((__INTPTR_TYPE__) (value2 + offset));
        offset = offset + 1;
        *temp_ptr = *aux_ptr;
        if (value3 == offset)
        {
          return offset;
        }
      }

    }
  }
  else
  {
    offset = 0;
    value->u32_14 = 1;
  }
  return offset;
}
