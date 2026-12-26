/* GT PSP EBOOT 0x001e89c8 - leaf helper */
#include "p2r9g_b07_00.h"
s32 p2r9g_p2r9g_b07_00_001e89c8(Arg0Object_189528 *value)
{
  Frame_001e89c8 frame;
  void *aux_ptr;
  s32 *temp_ptr;
  aux_ptr = (void *) GT_LOAD_P(u8, value->ptr_18);
  if ((((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) aux_ptr) - value->s32_14)))) >> 2) == 0)
  {
    aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_10);
    if (aux_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a3cd0);
    }
    frame.slot_20[0] = FUN_0026da68(aux_ptr);
    if (frame.slot_20[0] == 0xd)
    {
      aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_10);
      if (aux_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a3cd0);
      }
      frame.slot_20[0] = FUN_0026da68(aux_ptr);
      if (frame.slot_20[0] != 10)
      {
        temp_ptr = (void *) GT_LOAD_P(u8, value->ptr_18);
        if (temp_ptr == GT_LOAD_P(void, value->voidptr_1c))
        {
          fn_str_vector_m_insert_aux_004068a0(&value->s32_14, temp_ptr, frame.slot_20);
        }
        else
        {
          if (temp_ptr == 0)
          {
            aux_ptr = 0;
          }
          else
          {
            *temp_ptr = frame.slot_20[0];
            aux_ptr = (void *) GT_LOAD_P(u8, value->ptr_18);
          }
          GT_STORE_P(value->ptr_18 , (void *) (((u8 *) aux_ptr) + 4));
        }
      }
      frame.slot_20[0] = 10;
    }
  }
  else
  {
    frame.slot_20[0] = *((s32 *) (((u8 *) aux_ptr) + (-4)));
    GT_STORE_P(value->ptr_18 , (void *) (((u8 *) aux_ptr) + (-4)));
  }
  if (frame.slot_20[0] == 10)
  {
    value->s32_c = value->s32_c + 1;
  }
  return frame.slot_20[0];
}
