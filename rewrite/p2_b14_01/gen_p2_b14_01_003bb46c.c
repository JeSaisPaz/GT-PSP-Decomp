/* GT PSP EBOOT 0x003bb46c - leaf helper */
#include "p2_b14_01.h"
void *gen_p2_b14_01_003bb46c(Arg0Object_1422df *value, void *value2, void *value3)
{
  u8 *value3_bytes = (u8 *) value3;
  Frame_003bb46c frame;
  u32 *aux_ptr;
  s32 state;
  LocalView_p2_b14_01_003bb46c_tmp2 *object_ptr;
  void *temp_ptr;
  s32 offset;
  state = ((s32) ((u32) ((GT_LOAD_P(u8, value->ptr_4) - value3_bytes) >> 2) * 0xcccccccdu));
  object_ptr = value2;
  if (0 < state)
  {
    offset = 0;
    temp_ptr = value3;
    do
    {
      FUN_422e_003917d8(object_ptr, temp_ptr);
      FUN_003bacf0(((void *) object_ptr) + 4, (void *) (((u8 *) temp_ptr) + 4));
      aux_ptr = (void *) (((u8 *) temp_ptr) + 0x10);
      offset = offset + 1;
      temp_ptr = ((u8 *) temp_ptr) + 0x14;
      object_ptr->u32_10 = *aux_ptr;
      object_ptr = ((void *) object_ptr) + 0x14;
    }
    while (state != offset);
  }
  FUN_003bb3a8(object_ptr, GT_LOAD_P(u8, value->ptr_4), frame.slot_40);
  GT_STORE_P(value->ptr_4 , GT_LOAD_P(u8, value->ptr_4) - ((value3_bytes - ((u8 *) value2)) & 0xfffffffcU));
  return value2;
}
