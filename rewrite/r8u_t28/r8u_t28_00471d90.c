/* GT PSP EBOOT 0x00471d90 - leaf helper */
#include "r8u_t28.h"

GT_PTR32(u8) *r8u_t28_00471d90(GT_PTR32(u8) *object, GenObj_t28_arg1_9eba0d *object2)
{
  u32 added;
  u32 total;
  u32 current;
  u8 *cursor;
  u8 *cursor2;
  u8 *cursor3;
  cursor2 = GT_LOAD_P(void, object2->f_0);
  added = *((u32 *) (void *) (cursor2 + (-0xc)));
  if (added != 0)
  {
    cursor = GT_LOAD_P(u8, *object);
    total = (s32) (added + *((s32 *) (void *) (cursor + (-0xc))));
    if ((*((u32 *) (void *) (cursor + (-8))) < total) || (0 < *((s32 *) (void *) (cursor + (-4)))))
    {
      gen_callee2_00471840(object, total);
      cursor2 = GT_LOAD_P(void, object2->f_0);
      cursor = GT_LOAD_P(u8, *object);
      current = *((u32 *) (void *) (cursor + (-0xc)));
    }
    else
    {
      current = *((u32 *) (void *) (cursor + (-0xc)));
    }
    if (added == 1)
    {
      *(cursor + current) = *cursor2;
    }
    else
    {
      gen_callee_00375a88(cursor + current, cursor2, added);
    }
    cursor3 = GT_LOAD_P(u8, *object);
    *((u32 *) (void *) (cursor3 + (-4))) = 0;
    *((u32 *) (void *) (cursor3 + (-0xc))) = total;
    *(cursor3 + total) = gen_u8_004d7e28;
  }
  return object;
}
