/* GT PSP EBOOT 0x003a6d9c - leaf helper */
#include "p2r9g_b14_00.h"
u32 *p2r9g_p2r9g_b14_00_003a6d9c(Arg0Object_e295ef *value, u32 *object2, u32 *object3)
{
  Frame_003a6d9c frame;
  s32 state;
  u32 word;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 *aux_ptr;
  LocalView_p2r9g_b14_00_003a6d9c_ptr3 *object_ptr;
  LocalView_p2r9g_b14_00_003a6d9c_ptr3 *item_ptr;
  u32 *temp_ptr;
  LocalView_p2r9g_b14_00_003a6d9c_ptr5 *node_ptr;
  s32 offset;
  state = ((s32) ((u32) ((value->s32_4 - ((s32) ((__INTPTR_TYPE__) object3))) >> 2) * 0x2fa0be83u));
  node_ptr = (void *) object2;
  if (0 < state)
  {
    offset = 0;
    temp_ptr = object3;
    do
    {
      object_ptr = (void *) node_ptr;
      item_ptr = (void *) temp_ptr;
      if (((((u32) ((__UINTPTR_TYPE__) temp_ptr)) | ((u32) ((__UINTPTR_TYPE__) node_ptr))) & 3) == 0)
      {
        do
        {
          word = item_ptr->u32_4;
          data_word = item_ptr->u32_8;
          field_value = item_ptr->u32_c;
          object_ptr->u32_0 = item_ptr->u32_0;
          item_ptr = ((void *) item_ptr) + 0x10;
          aux_ptr = ((void *) object_ptr) + 0x10;
          object_ptr->u32_4 = word;
          object_ptr->u32_8 = data_word;
          object_ptr->u32_c = field_value;
          object_ptr = (void *) aux_ptr;
        }
        while (((void *) item_ptr) != ((u32 *) (((u8 *) temp_ptr) + 160)));
        *aux_ptr = item_ptr->u32_0;
      }
      else
      {
        do
        {
          word = item_ptr->u32_0;
          data_word = item_ptr->u32_4;
          field_value = item_ptr->u32_8;
          raw_word = item_ptr->u32_c;
          item_ptr = ((void *) item_ptr) + 0x10;
          object_ptr->u32_0 = word;
          object_ptr->u32_4 = data_word;
          aux_ptr = ((void *) object_ptr) + 0x10;
          object_ptr->u32_8 = field_value;
          object_ptr->u32_c = raw_word;
          object_ptr = (void *) aux_ptr;
        }
        while (((void *) item_ptr) != ((u32 *) (((u8 *) temp_ptr) + 160)));
        *aux_ptr = item_ptr->u32_0;
      }
      object_ptr = (LocalView_p2r9g_b14_00_003a6d9c_ptr3 *) (((u8 *) temp_ptr) + 168);
      offset = offset + 1;
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + 172);
      node_ptr->u32_a8 = object_ptr->u32_0;
      node_ptr = ((void *) node_ptr) + 0xac;
    }
    while (state != offset);
  }
  FUN_003a6d78(node_ptr, value->u32_4, frame.slot_20);
  value->u32_4 = value->s32_4 - ((((u8 *) object3) - ((u8 *) object2)) & 0xfffffffcU);
  return object2;
}
