/* GT PSP EBOOT 0x0029a880 - leaf helper */
#include "p3_alclean_04.h"
s32 p3al_p3_alclean_04_0029a880(Arg0Object_c799d8 *object)
{
  s8 word;
  u32 offset;
  s8 *aux_ptr;
  s32 value;
  aux_ptr = GT_LOAD_P(void, object->voidptr_0);
  value = 0;
  word = *aux_ptr;
  while (offset = (((s32) word) - 0x30U) & 0xff, ((s32) (__INTPTR_TYPE__) offset) < 10)
  {
    aux_ptr = (void *) (((u8 *) aux_ptr) + 1);
    value = offset + (value * 10);
    word = *aux_ptr;
  }

  GT_STORE_P(object->ptr_0 , aux_ptr);
  return value;
}
