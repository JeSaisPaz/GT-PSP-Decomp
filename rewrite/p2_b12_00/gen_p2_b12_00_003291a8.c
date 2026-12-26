/* GT PSP EBOOT 0x003291a8 - leaf helper */
#include "p2_b12_00.h"
s32 gen_p2_b12_00_003291a8(Arg0Object_65ac2b *value)
{
  u32 state;
  LocalView_p2_b12_00_003291a8_tmp2 *object_ptr;
  u32 offset;
  s32 delta;
  void *aux_ptr;
  aux_ptr = ((void *) value) + 0x58;
  FUN_0b9f_00330d40(aux_ptr);
  delta = 0x10;
  do
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b12_00_003291a8_tmp2, value->ptr_4c);
    offset = 0x10;
    if (object_ptr != 0)
    {
      do
      {
        state = GT_LOAD_P(u8, object_ptr->ptr_4) - ((u8 *) object_ptr);
        object_ptr = GT_LOAD_P(LocalView_p2_b12_00_003291a8_tmp2, object_ptr->ptr_c);
        if (offset < state)
        {
          offset = state;
        }
      }
      while (object_ptr != 0);
      if (offset != 0x10)
      {
        delta = offset - 0x10;
        goto label_1;
      }
    }
    delta = delta + (-1);
    value = ((void *) value) + (-4);
    if (delta == 0)
    {
      delta = 0;
      label_1:
      FUN_4218_00330d80(aux_ptr);

      return delta;
    }
  }
  while (1);
}
