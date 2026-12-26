/* GT PSP EBOOT 0x003abd74 - leaf helper */
#include "p2r9s_b14_01.h"
u32 *fn_str_basic_string_insert_003abd74(Arg0Object_6a98d4 *object, u32 value2, void *value3, u32 value4)
{
  u32 *aux_ptr;
  u32 offset;
  u8 *temp_ptr;
  u8 *call_ptr;
  void *data_ptr;
  LocalView_p2r9s_b14_01_003abd74_tmp3 *object_ptr;
  u8 *cursor;
  s32 index;
  u64 result;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b14_01_003abd74_tmp3, object->ptr_0);
  offset = ((u32 *) object_ptr)[-12];
  if (offset < value2)
  {
    FUN_00356edc(gen_str_0049c9e0);
  }
  result = (((u64) offset) << 32) | ((u32) (value3 < ((void *) object_ptr)));
  data_ptr = value3;
  if ((0x3ffffffc - offset) < value4)
  {
    result = FUN_00356ddc(gen_str_0049c9e0);
  }
  if (((((s32) result) != 0) || ((((void *) object_ptr) + ((s32) (((u64) result) >> 0x20))) < value3)) || (0 < ((s32 *) object_ptr)[-4]))
  {
    aux_ptr = (void *) FUN_00390540(object, value2, 0, data_ptr, value4);
    return aux_ptr;
  }
  FUN_003903a0(object, value2, 0, value4);
  call_ptr = ((u8 *) GT_LOAD_P(LocalView_p2r9s_b14_01_003abd74_tmp3, object->ptr_0)) + (((u8 *) data_ptr) - ((u8 *) object_ptr));
  temp_ptr = call_ptr + value4;
  cursor = ((u8 *) GT_LOAD_P(LocalView_p2r9s_b14_01_003abd74_tmp3, object->ptr_0)) + value2;
  if (cursor < temp_ptr)
  {
    index = cursor - call_ptr;
    if (call_ptr < cursor)
    {
      if (index == 1)
      {
        *cursor = *call_ptr;
      }
      else
      {
        FUN_00375a88(cursor, call_ptr, index);
      }
      if ((value4 - index) == 1)
      {
        cursor[index] = cursor[value4];
      }
      else
      {
        FUN_af41_00375a88((u32 *) (cursor + index), cursor + value4, value4 - index);
      }
    }
    else
      if (value4 == 1)
    {
      *cursor = *temp_ptr;
    }
    else
    {
      FUN_00375a88(cursor, temp_ptr, value4);
    }
  }
  else
    if (value4 == 1)
  {
    *cursor = *call_ptr;
  }
  else
  {
    FUN_00375a88(cursor, call_ptr, value4);
  }
  return (void *) object;
}
