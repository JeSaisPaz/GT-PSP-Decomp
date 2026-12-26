/* GT PSP EBOOT 0x00205530 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_00205530(Arg0Object_399c57 *value, u32 value2)
{
  Frame_00205530 frame;
  u32 offset;
  u32 delta;
  s32 distance;
  s32 stride;
  s32 *aux_ptr;
  value->u32_1a0 = (value->u32_1a0 & 0xffffffdf) | ((value2 & 1) << 5);
  if (((value2 & 1) != 0) && ((aux_ptr = &value->s32_100, value->s32_100 == value->s32_104)))
  {
    offset = (((value->s32_ec - value->s32_e8) >> 2) + 1) * (((value->s32_f8 - value->s32_f4) >> 2) + 1);
    FUN_001f609c(frame.slot_30);
    delta = (value->s32_104 - value->s32_100) >> 4;
    if (offset < delta)
    {
      FUN_0040e2c8(aux_ptr, value->s32_100 + (offset * 0x10), *((u32 *) (((u8 *) value) + 0x104)));
    }
    else
    {
      fn_str_vector_m_fill_insert_0040ebdc(aux_ptr, value->s32_104, offset - delta, frame.slot_30);
    }
    FUN_001f5b74(frame.slot_30);
    if (0 < ((s32) offset))
    {
      delta = 0;
      distance = *aux_ptr;
      while (1)
      {
        stride = delta * 0x10;
        delta = delta + 1;
        FUN_001f7570(stride + distance, ((void *) value) + 0x10c);
        if (offset == delta)
          break;
        distance = *aux_ptr;
      }

    }
  }
  return;
}
