/* GT PSP EBOOT 0x00471e68 - leaf helper */
#include "r8u_t28.h"

GT_PTR32(u8) *r8u_t28_00471e68(GT_PTR32(u8) *object, u8 value2)
{
  u8 *cursor;
  u8 *cursor2;
  u32 current;
  u32 total;
  cursor2 = GT_LOAD_P(u8, *object);
  current = *((u32 *) (void *) (cursor2 + (-0xc)));
  total = current + 1;
  if ((*((u32 *) (void *) (cursor2 + (-8))) < total) || (0 < *((s32 *) (void *) (cursor2 + (-4)))))
  {
    gen_callee2_00471840(object, total);
    cursor2 = GT_LOAD_P(u8, *object);
    current = *((u32 *) (void *) (cursor2 + (-0xc)));
  }
  *(cursor2 + current) = value2;
  cursor = GT_LOAD_P(u8, *object);
  *((u32 *) (void *) (cursor + (-4))) = 0;
  *((u32 *) (void *) (cursor + (-0xc))) = total;
  *(cursor + total) = gen_u8_004d7e28;
  return object;
}
