/* GT PSP EBOOT 0x003191f4 - leaf helper */
#include "gen_bulk2_2c_n.h"

u64 gen_2c_n_003191f4(u8 *object)
{
  u8 offset;
  s32 offset2;
  u32 offset3;
  u32 state;
  u32 offset4;
  u32 offset5;
  s32 offset6;
  u8 *cursor;
  s32 offset7;
  u32 offset8;
  s32 offset9;
  s32 offset10;
  offset2 = gen_callee_00331f60(object);
  cursor = object;
  if (object == (((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object)))))))))))) + offset2))
  {
    offset5 = 0;
    offset6 = 0;
    offset2 = 0;
    offset4 = 0;
    offset7 = 0;
    offset8 = 0;
    offset10 = 0;
    offset9 = 0;
  }
  else
  {
    offset6 = 0;
    offset4 = 0;
    do
    {
      offset = *cursor;
      cursor = cursor + 1;
      offset5 = offset4 + offset;
      offset6 = ((u32) (offset5 < offset4)) + offset6;
      offset4 = offset5;
    }
    while (cursor != (object + offset2));
    offset4 = (offset5 >> 0x14) | (offset6 * 0x1000);
    offset2 = offset5 * 0x1000;
    offset8 = (offset5 >> 8) | (offset6 * 0x1000000);
    offset7 = offset5 * 0x1000000;
    offset10 = offset5 * 0x10;
    offset9 = offset5 * 0x10000;
  }
  offset3 = offset5 + offset2;
  state = offset3 + offset7;
  offset4 = (((((offset9 + offset10) + ((u32) (state < offset3))) + ((u32) (offset3 < offset5))) + offset6) + offset4) + offset8;
  if (object != cursor)
  {
    do
    {
      offset5 = state >> 0x19;
      state = ((u32) (*object)) + ((offset4 >> 0x19) | (state << 7));
      offset4 = ((u32) (state < (*object))) + (offset5 | (offset4 << 7));
      object = object + 1;
    }
    while (object != cursor);
  }
  return (((u64) offset4) << 32) | ((u32) state);
}
