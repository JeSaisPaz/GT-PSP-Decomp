/* GT PSP EBOOT 0x0037d9b4 - leaf helper */
#include "p2r9g_b13_01.h"
LocalView_p2r9g_b13_01_0037d9b4_tmp *p2r9g_p2r9g_b13_01_0037d9b4(u32 value, Arg1Object_e3ce39 *value2, u32 value3)
{
  LocalView_p2r9g_b13_01_0037d9b4_tmp *object_ptr;
  u32 state;
  u32 *aux_ptr;
  u32 *temp_ptr;
  s32 offset;
  LocalView_p2r9g_b13_01_0037d9b4_ptr3 *item_ptr;
  u32 *call_ptr;
  s32 delta;
  s32 distance;
  s32 stride;
  delta = ((s32) value3) >> 5;
  stride = delta + value2->s32_10;
  distance = stride + 1;
  offset = value2->s32_4;
  for (object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_0037d9b4_tmp, value2->ptr_8); ((u32) ((__UINTPTR_TYPE__) object_ptr)) < ((u32) distance); object_ptr = (LocalView_p2r9g_b13_01_0037d9b4_tmp *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) object_ptr)) << 1)))
  {
    offset = offset + 1;
  }

  object_ptr = (void *) FUN_c4a2_0037e260(value, offset);
  item_ptr = ((void *) object_ptr) + 0x14;
  if (0 < delta)
  {
    offset = 0;
    do
    {
      offset = offset + 1;
      item_ptr->u32_0 = 0;
      item_ptr = (void *) (&item_ptr->u32_4);
    }
    while (delta != offset);
  }
  aux_ptr = ((void *) value2) + 0x14;
  value3 = value3 & 0x1f;
  call_ptr = aux_ptr + value2->s32_10;
  if (value3 == 0)
  {
    do
    {
      temp_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
      item_ptr->u32_0 = *aux_ptr;
      if (call_ptr <= temp_ptr)
        break;
      aux_ptr = (u32 *) (((u8 *) aux_ptr) + 8);
      item_ptr->u32_4 = *temp_ptr;
      item_ptr = ((void *) item_ptr) + 8;
    }
    while (aux_ptr < call_ptr);
  }
  else
  {
    state = 0;
    do
    {
      item_ptr->u32_0 = state | ((*aux_ptr) << value3);
      item_ptr = (void *) (&item_ptr->u32_4);
      state = *aux_ptr;
      aux_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
      state = state >> ((0x20 - value3) & 0x1f);
    }
    while (aux_ptr < call_ptr);
    item_ptr->u32_0 = state;
    if (state != 0)
    {
      distance = stride + 2;
    }
  }
  object_ptr->s32_10 = distance + (-1);
  FUN_3d38_0037e318(value, value2);
  return object_ptr;
}
