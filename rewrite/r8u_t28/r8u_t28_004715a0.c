/* GT PSP EBOOT 0x004715a0 - leaf helper */
#include "r8u_t28.h"

GT_PTR32(u8) *r8u_t28_004715a0(GT_PTR32(u8) *object, GT_PTR32(u8) *object2)
{
  u8 *cursor;
  cursor = GT_LOAD_P(u8, *object2);
  if ((-1) < (*((s32 *) (void *) (cursor + (-4)))))
  {
    gen_callee_00471524(object2);
    cursor = GT_LOAD_P(u8, *object2);
  }
  GT_STORE_P(*object, cursor + (*((s32 *) (void *) (cursor + (-0xc)))));
  return object;
}
