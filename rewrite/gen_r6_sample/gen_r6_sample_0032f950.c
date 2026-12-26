/* GT PSP EBOOT 0x0032f950 - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r6_sample_0032f950(u32 value)
{
  u32 offset;
  u32 *cursor;
  s32 offset2;
  s32 state;
  gen_callee_00330d40(gen_arrs32_00565214);
  offset = gen_callee_0032f898(value);
  if ((-1) < ((s32) offset))
  {
    gen_data_0056525c = gen_data_0056525c + (-1);
    if (((s32) (__INTPTR_TYPE__) ((u32) ((s32) offset))) < ((s32) (__INTPTR_TYPE__) gen_data_0056525c))
    {
      state = gen_data_0056525c - offset;
      cursor = (u32 *) (void *) gen_arru8_0056521c + offset + 1;
      offset2 = 0;
      do
      {
        offset2 = offset2 + 1;
        cursor[(s32) (offset - (offset + 1))] = *cursor;
        cursor = ((void *) cursor) + 4;
      }
      while (offset2 != state);
      offset = offset + offset2;
    }
  }
  gen_callee_00330d80(gen_arrs32_00565214);
  return (~offset) >> 0x1f;
}
