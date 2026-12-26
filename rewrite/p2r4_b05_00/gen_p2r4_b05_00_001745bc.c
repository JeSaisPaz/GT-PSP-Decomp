/* GT PSP EBOOT 0x001745bc - leaf helper */
#include "p2r4_b05_00.h"
void gen_p2r4_b05_00_001745bc(Arg0Object_719e19 *value, s32 value2)
{
  s32 offset;
  u32 delta;
  s32 state;
  u32 *aux_ptr;
  if (value2 < 0)
  {
    if (value2 == (-1))
    {
      state = value->s32_80 + (-1);
      offset = value->s32_80 + 0x1e;
      if ((-1) < state)
      {
        offset = state;
      }
      delta = GenSrem(state, 0x20);
      aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_7c)) + ((offset >> 5) * 4));
      if (((s32) delta) < 0)
      {
        delta = delta + 0x20;
        aux_ptr = (u32 *) (((u8 *) aux_ptr) + (-4));
      }
      *aux_ptr = (*aux_ptr) & (~(1 << (delta & 0x1f)));
      return;
    }
  }
  else
  {
    offset = value->s32_78 + value2;
    if (value2 < ((value->s32_80 + ((value->s32_7c - value->s32_74) * 8)) - value->s32_78))
    {
      state = offset + 0x1f;
      if ((-1) < offset)
      {
        state = offset;
      }
      delta = GenSrem(offset, 0x20);
      aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_74)) + ((state >> 5) * 4));
      if (((s32) delta) < 0)
      {
        delta = delta + 0x20;
        aux_ptr = (u32 *) (((u8 *) aux_ptr) + (-4));
      }
      *aux_ptr = (*aux_ptr) & (~(1 << (delta & 0x1f)));
      return;
    }
  }
  return;
}
