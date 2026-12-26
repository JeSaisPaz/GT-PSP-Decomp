/* GT PSP EBOOT 0x0037d488 - leaf helper */
#include "p2r9g_b13_01.h"
LocalView_p2r9g_b13_01_0037d488_tmp *p2r9g_p2r9g_b13_01_0037d488(u32 value, u8 *value2, s32 value3, s32 value4, u32 value5)
{
  LocalView_p2r9g_b13_01_0037d488_tmp *object_ptr;
  s32 word;
  s8 *aux_ptr;
  s32 offset;
  s8 *temp_ptr;
  object_ptr = (LocalView_p2r9g_b13_01_0037d488_tmp *) ((__INTPTR_TYPE__) ((value4 + 8) / 9));
  offset = 0;
  if (1 < ((s32) (((u32) ((__UINTPTR_TYPE__) object_ptr)))))
  {
    word = 1;
    do
    {
      word = word << 1;
      offset = offset + 1;
    }
    while (((s32) (((u32) word))) < ((s32) (((u32) ((__UINTPTR_TYPE__) object_ptr)))));
  }
  object_ptr = (void *) FUN_c4a2_0037e260(value, offset);
  object_ptr->u32_14 = value5;
  aux_ptr = (void *) (value2 + 10);
  offset = 9;
  object_ptr->u32_10 = 1;
  if (9 < value3)
  {
    aux_ptr = (void *) (value2 + 9);
    while (1)
    {
      object_ptr = (void *) FUN_0037d378(value, object_ptr, 10, (*aux_ptr) + (-0x30));
      offset = offset + 1;
      if (offset == value3)
        break;
      aux_ptr = (void *) (((u8 *) aux_ptr) + 1);
    }

    aux_ptr = (void *) (((u8 *) aux_ptr) + 2);
  }
  if (value4 <= offset)
  {
    return object_ptr;
  }
  temp_ptr = (void *) (((u8 *) aux_ptr) + (value4 - offset));
  do
  {
    object_ptr = (void *) FUN_0037d378(value, object_ptr, 10, (*aux_ptr) + (-0x30));
    aux_ptr = (void *) (((u8 *) aux_ptr) + 1);
  }
  while (aux_ptr != temp_ptr);
  return object_ptr;
}
