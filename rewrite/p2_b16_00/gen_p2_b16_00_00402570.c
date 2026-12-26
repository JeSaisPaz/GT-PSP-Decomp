/* GT PSP EBOOT 0x00402570 - leaf helper */
#include "p2_b16_00.h"
void *gen_p2_b16_00_00402570(Arg0Object_1422df *value, void *value2, void *value3)
{
  u8 *value3_bytes = (u8 *) value3;
  Frame_00402570 frame;
  void *aux_ptr;
  void *temp_ptr;
  s32 offset;
  s32 state;
  state = (GT_LOAD_P(u8, value->ptr_4) - value3_bytes) >> 4;
  temp_ptr = value2;
  if (0 < state)
  {
    offset = 0;
    aux_ptr = value3;
    do
    {
      offset = offset + 1;
      FUN_3978_001601c4(temp_ptr, aux_ptr);
      aux_ptr = ((u8 *) aux_ptr) + 0x10;
      temp_ptr = ((u8 *) temp_ptr) + 0x10;
    }
    while (state != offset);
  }
  FUN_00402560(temp_ptr, GT_LOAD_P(u8, value->ptr_4), frame.slot_40);
  GT_STORE_P(value->ptr_4 , GT_LOAD_P(u8, value->ptr_4) - ((value3_bytes - ((u8 *) value2)) & 0xfffffff0U));
  return value2;
}
