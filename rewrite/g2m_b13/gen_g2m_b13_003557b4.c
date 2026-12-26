/* GT PSP EBOOT 0x003557b4 - leaf helper */
#include "g2m_b13.h"
void gen_g2m_b13_003557b4(Arg0Object_0a06cd *value)
{
  u32 index;
  u32 state;
  u32 *cursor;
  u32 *aux_ptr;
  state = value->u32_27c & value->u32_278;
  if (((state & 0x10) != 0) && (3 < ((u8) (value->u8_254 - 4U))))
  {
    state = state & 0xffffffef;
  }
  if (state != 0)
  {
    aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_5c);
    value->u32_27c = value->u32_27c & (~state);
    state = ((state >> 1) & 0x55555555) | ((state & 0x55555555) << 1);
    state = ((state >> 2) & 0x33333333) | ((state & 0x33333333) << 2);
    state = ((state >> 4) & 0xf0f0f0f) | ((state & 0xf0f0f0f) << 4);
    state = ((state >> 8) & 0xff00ff) | ((state & 0xff00ff) << 8);
    state = (state >> 0x10) | (state << 0x10);
    cursor = ((void *) value) + 0x248;
    do
    {
      index = GenClz((u32) ((__UINTPTR_TYPE__) state));
      state = (state << (index & 0x1f)) << 1;
      *aux_ptr = cursor[index];
      cursor = (u32 *) ((((u8 *) cursor) + (index * 4)) + 4);
      aux_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
    }
    while (state != 0);
    GT_STORE_P(value->ptr_5c , (void *) aux_ptr);
  }
  return;
}
