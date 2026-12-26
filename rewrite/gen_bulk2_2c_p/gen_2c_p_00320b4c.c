/* GT PSP EBOOT 0x00320b4c - consume buffered sample data and report how many entries were copied */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_00320b4c(GenObj_2c_p_arg0_47d8bd *object, void *destination_raw, u32 max_count)
{
  u32 copied_count;
  u32 end_index;
  u32 remaining;
  s32 start_index;
  s32 stride;
  u32 limit;
  u8 *source;
  u8 *destination;

  copied_count = object->f_c_u32;
  if (max_count < object->f_c_u32)
  {
    copied_count = max_count;
  }
  if (copied_count == 0)
  {
    return 0;
  }
  start_index = object->f_8;
  stride = object->f_14;
  limit = object->f_18;
  destination = destination_raw;
  source = (u8 *)GT_LOAD_P(void, object->f_10) + (start_index * stride);
  end_index = copied_count + (u32)start_index;
  remaining = copied_count;
  if (limit < end_index)
  {
    stride = (s32)((limit - (u32)start_index) * (u32)stride);
    remaining = end_index - limit;
    gen_callee_00375a88((u32 *)(void *)destination, (u32 *)(void *)source, (u32)stride);
    destination = destination + stride;
    source = (u8 *)GT_LOAD_P(void, object->f_10);
    stride = object->f_14;
    end_index = remaining;
  }
  gen_callee_00375a88((u32 *)(void *)destination, (u32 *)(void *)source, (u32)(remaining * (u32)stride));
  object->f_8_u32 = end_index;
  object->f_c_u32 = object->f_c_u32 - copied_count;
  return copied_count;
}
