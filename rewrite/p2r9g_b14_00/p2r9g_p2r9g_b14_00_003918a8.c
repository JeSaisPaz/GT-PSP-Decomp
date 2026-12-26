/* GT PSP EBOOT 0x003918a8 - leaf helper */
#include "p2r9g_b14_00.h"
void p2r9g_p2r9g_b14_00_003918a8(Arg0Object_5d3dec *object, s32 *object2)
{
  s32 word;
  u8 *aux_ptr;
  void *cursor;
  if ((*((s32 *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (-4)))) < 0)
  {
    *((u32 *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (-4))) = 0;
  }
  cursor = (void *) ((__INTPTR_TYPE__) (*object2));
  if ((*((s32 *) (cursor + (-4)))) < 0)
  {
    *((u32 *) (cursor + (-4))) = 0;
    cursor = (void *) ((__INTPTR_TYPE__) (*object2));
    word = object->s32_0;
  }
  else
  {
    word = object->s32_0;
  }
  GT_STORE_P(object->ptr_0 , (void *) cursor);
  *object2 = word;
  return;
}
