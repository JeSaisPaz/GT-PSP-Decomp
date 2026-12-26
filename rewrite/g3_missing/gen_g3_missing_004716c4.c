/* GT PSP EBOOT 0x004716c4 - leaf helper */
#include "g3_missing.h"
void *gen_g3_missing_004716c4(s32 *object, s32 value2)
{
  u8 *aux_ptr;
  void *cursor;
  cursor = (void *) ((__INTPTR_TYPE__) (*object));
  if ((-1) < (*((s32 *) (cursor + (-4)))))
  {
    FUN_00471524(object);
    cursor = (void *) ((__INTPTR_TYPE__) (*object));
  }
  return cursor + value2;
}
