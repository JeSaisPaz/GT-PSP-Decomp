/* GT PSP EBOOT 0x00471648 - leaf helper */
#include "g2x_extra.h"
void *gen_g2x_extra_00471648(s32 *object)
{
  u8 *aux_ptr;
  void *cursor;
  cursor = (void *) ((__INTPTR_TYPE__) (*object));
  if ((-1) < (*((s32 *) (cursor + (-4)))))
  {
    FUN_00471524(object);
    cursor = (void *) ((__INTPTR_TYPE__) (*object));
  }
  return cursor;
}
