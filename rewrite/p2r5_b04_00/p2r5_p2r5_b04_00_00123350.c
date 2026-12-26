/* GT PSP EBOOT 0x00123350 - leaf helper */
#include "p2r5_b04_00.h"
void p2r5_p2r5_b04_00_00123350(Arg0Object_128980 *value, s32 value2, Arg2Object_9266ff *value3)
{
  s32 *aux_ptr;
  s32 offset;
  void *temp_ptr;
  value = (Arg0Object_128980 *) (((u8 *) (((void *) value) + (value2 * 0x10))) + 0x2180);
  value->u32_8 = 0;
  temp_ptr = GT_LOAD_P(void, value->voidptr_4);
  GT_STORE_P(value->ptr_4 , (void *) ((void *) value3));
  if (value3->s32_4 != (-1))
  {
    aux_ptr = &value3->s32_4;
    offset = 1;
    while (1)
    {
      aux_ptr = (s32 *) (((u8 *) aux_ptr) + 8);
      value->s32_8 = offset;
      if ((*aux_ptr) == (-1))
        break;
      offset = offset + 1;
    }

  }
  if (temp_ptr != value3)
  {
    value->u32_c = 0;
  }
  value->u32_10 = value->u32_c;
  return;
}
