/* GT PSP EBOOT 0x00326868 - leaf helper */
#include "p2r9s_b12_00.h"
s32 p2r9s_p2r9s_b12_00_00326868(Arg0Object_9bbca5 *object, u32 value2)
{
  s32 state;
  u32 word;
  u32 value;
  u32 *aux_ptr;
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_4)) + ((((s32) value2) >> 5) * 4));
  value = ((u32) ((-1) << (value2 & 0x1f))) >> (value2 & 0x1f);
  value2 = value2 & 0xffffffe0;
  while (1)
  {
    if (object->s32_0 <= ((s32) value2))
    {
      return -1;
    }
    word = *aux_ptr;
    aux_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
    if (((u32) GenClz((u32) ((__UINTPTR_TYPE__) (value & word)))) < 0x20)
      break;
    value2 = value2 + 0x20;
    value = 0xffffffff;
  }

  state = value2 + GenClz((u32) ((__UINTPTR_TYPE__) (value & word)));
  if (state < object->s32_0)
  {
    return state;
  }
  return -1;
}
