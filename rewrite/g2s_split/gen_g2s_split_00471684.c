/* GT PSP EBOOT 0x00471684 - leaf helper */
#include "g2s_split.h"
void *gen_g2s_split_00471684(s32 *object)
{
  u8 *aux_ptr;
  void *cursor;
  cursor = (void *) ((__INTPTR_TYPE__) (*object));
  if ((-1) < (*((s32 *) (cursor + (-4)))))
  {
    FUN_00471524(object);
    cursor = (void *) ((__INTPTR_TYPE__) (*object));
  }
  return cursor + (*((s32 *) (cursor + (-0xc))));
}
