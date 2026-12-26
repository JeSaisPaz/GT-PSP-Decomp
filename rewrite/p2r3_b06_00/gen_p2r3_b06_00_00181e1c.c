/* GT PSP EBOOT 0x00181e1c - leaf helper */
#include "p2r3_b06_00.h"
void gen_p2r3_b06_00_00181e1c(u32 value, Arg1Object_9eba0d *object2)
{
  s8 *aux_ptr;
  s8 *cursor;
  s32 index;
  s32 state;
  index = 0;
  FUN_001e87bc(value, 0x22);
  aux_ptr = GT_LOAD_P(void, object2->voidptr_0);
  state = *((s32 *) (((u8 *) aux_ptr) + (-0xc)));
  cursor = aux_ptr;
  if (0 < state)
  {
    while (1)
    {
      if ((*aux_ptr) == '\"')
      {
        FUN_001e87bc(value, 0x5c);
        cursor = GT_LOAD_P(void, object2->voidptr_0);
      }
      if (cursor[index] == '\\')
      {
        FUN_001e87bc(value, 0x5c);
        cursor = GT_LOAD_P(void, object2->voidptr_0);
      }
      cursor = (void *) (((u8 *) cursor) + index);
      index = index + 1;
      FUN_001e87bc(value, (s32) (*cursor));
      if (state == index)
        break;
      cursor = GT_LOAD_P(void, object2->voidptr_0);
      aux_ptr = (void *) (((u8 *) cursor) + index);
    }

  }
  FUN_001e87bc(value, 0x22);
  return;
}
