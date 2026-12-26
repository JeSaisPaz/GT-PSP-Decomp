/* GT PSP EBOOT 0x00355728 - leaf helper */
#include "g2m_b13.h"
void gen_g2m_b13_00355728(Arg0Object_171bb6 *value)
{
  u32 offset;
  u32 word;
  u32 state;
  u32 *aux_ptr;
  s32 delta;
  word = value->u32_70 & 0x3ffff;
  state = ((word ^ value->u32_40) | value->u32_44) & value->u32_48;
  if (state != 0)
  {
    aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_5c);
    value->u32_44 = value->u32_44 & (~state);
    delta = 0x37;
    value->u32_40 = ((~state) & value->u32_40) | (word & state);
    do
    {
      offset = GenClz((u32) ((__UINTPTR_TYPE__) state));
      word = word << (offset & 0x1f);
      delta = (delta - offset) + (-1);
      state = (state << (offset & 0x1f)) << 1;
      *aux_ptr = (delta * 0x1000000) | (word >> 0x1f);
      word = word << 1;
      aux_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
    }
    while (state != 0);
    GT_STORE_P(value->ptr_5c , (void *) aux_ptr);
  }
  return;
}
