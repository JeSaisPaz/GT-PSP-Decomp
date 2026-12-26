/* GT PSP EBOOT 0x0040abc0 - leaf helper */
#include "p2_b16_00.h"
void *gen_p2_b16_00_0040abc0(Arg0Object_1422df *value, void *value2, void *value3)
{
  u8 *value3_bytes = (u8 *) value3;
  Frame_0040abc0 frame;
  s32 state;
  void *aux_ptr;
  void *temp_ptr;
  s32 offset;
  state = ((s32) ((u32) ((GT_LOAD_P(u8, value->ptr_4) - value3_bytes) >> 2) * 0xaaaaaaabu));
  temp_ptr = value2;
  if (0 < state)
  {
    offset = 0;
    aux_ptr = value3;
    do
    {
      offset = offset + 1;
      if (aux_ptr != temp_ptr)
      {
        FUN_0040a654(temp_ptr, aux_ptr);
      }
      aux_ptr = ((u8 *) aux_ptr) + 0xc;
      temp_ptr = ((u8 *) temp_ptr) + 0xc;
    }
    while (state != offset);
  }
  FUN_00409cf0(temp_ptr, GT_LOAD_P(u8, value->ptr_4), frame.slot_40);
  GT_STORE_P(value->ptr_4 , GT_LOAD_P(u8, value->ptr_4) - ((value3_bytes - ((u8 *) value2)) & 0xfffffffcU));
  return value2;
}
