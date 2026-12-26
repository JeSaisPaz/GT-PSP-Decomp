/* GT PSP EBOOT 0x004726e8 - leaf helper */
#include "r8u_t29.h"

void r8u_t29_004726e8(GT_PTR32(u8) *object, GT_PTR32(u8) *object2)
{
  s32 state;
  u8 *cursor;
  u8 *cursor2;
  cursor2 = GT_LOAD_P(u8, *object);
  if ((*((s32 *) (void *) (cursor2 + (-4)))) < 0)
  {
    *((u32 *) (void *) (cursor2 + (-4))) = 0;
  }
  cursor = GT_LOAD_P(u8, *object2);
  state = *((s32 *) (void *) (cursor + (-4)));
  GT_STORE_P(*object, cursor);
  if (state < 0)
  {
    *((u32 *) (void *) (cursor + (-4))) = 0;
    GT_STORE_P(*object2, cursor2);
    return;
  }
  GT_STORE_P(*object2, cursor2);
  return;
}
