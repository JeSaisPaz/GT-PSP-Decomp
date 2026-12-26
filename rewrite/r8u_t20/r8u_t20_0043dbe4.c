/* GT PSP EBOOT 0x0043dbe4 - leaf helper */
#include "r8u_t20.h"

void r8u_t20_0043dbe4(void *value, GenObj_t20_arg1_9eba0d *object2, s32 value3)
{
  void *cursor;
  s32 offset;
  s32 offset2;
  gen_callee_0043d30c(value, object2);
  cursor = GT_LOAD_P(void, object2->f_0);
  if ((cursor != 0) && ((offset2 = 0, value3 != 0)))
  {
    while (1)
    {
      offset = offset2 * 4;
      gen_callee_0043d2a4(value, cursor + offset);
      offset2 = offset2 + 1;
      gen_callee_002f58c0(*((u32 *) (GT_LOAD_P(void, object2->f_0) + offset)), value);
      if (value3 == offset2)
        break;
      cursor = GT_LOAD_P(void, object2->f_0);
    }

  }
  return;
}
