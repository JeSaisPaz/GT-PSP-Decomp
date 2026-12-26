/* GT PSP EBOOT 0x002ed124 - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002ed124(Arg0Object_5e4e02 *object)
{
  s32 state;
  s32 offset;
  void *aux_ptr;
  void *temp_ptr;
  temp_ptr = GT_LOAD_P(void, object->voidptr_4);
  aux_ptr = GT_LOAD_P(void, object->voidptr_0);
  if (aux_ptr == temp_ptr)
  {
    return;
  }
  state = (((u8 *) temp_ptr) - ((u8 *) aux_ptr)) >> 3;
  offset = 0;
  if (state != 1)
  {
    do
    {
      state = state >> 1;
      offset = offset + 1;
    }
    while (state != 1);
    offset = offset * 2;
  }
  FUN_0043aee0(aux_ptr, temp_ptr, offset);
  FUN_0043a9b0(aux_ptr, temp_ptr);
  return;
}
