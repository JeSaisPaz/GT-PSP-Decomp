/* GT PSP EBOOT 0x00329234 - leaf helper */
#include "p2_b12_00.h"
void *gen_p2_b12_00_00329234(Arg0Object_86e063 *value)
{
  LocalView_p2_b12_00_00329234_tmp *object_ptr;
  s32 offset;
  void *cursor;
  void *aux_ptr;
  aux_ptr = ((void *) value) + 0x58;
  FUN_0b9f_00330d40(aux_ptr);
  offset = 0;
  cursor = 0;
  do
  {
    for (object_ptr = GT_LOAD_P(LocalView_p2_b12_00_00329234_tmp, value->ptr_10); object_ptr != 0; object_ptr = GT_LOAD_P(LocalView_p2_b12_00_00329234_tmp, object_ptr->ptr_c))
    {
      cursor = (LocalView_p2_b12_00_00329234_tmp *) (((GT_LOAD_P(u8, object_ptr->ptr_4) - ((u8 *) object_ptr)) + cursor) + (-0x10));
    }

    offset = offset + 1;
    value = ((void *) value) + 4;
  }
  while (offset != 0x10);
  FUN_4202_00330d80(aux_ptr);
  return cursor;
}
