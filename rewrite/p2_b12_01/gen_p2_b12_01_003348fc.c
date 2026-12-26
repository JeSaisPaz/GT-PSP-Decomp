/* GT PSP EBOOT 0x003348fc - leaf helper */
#include "p2_b12_01.h"
void gen_p2_b12_01_003348fc(Arg0Object_7745c3 *value)
{
  u8 *cursor;
  while (1)
  {
    cursor = GT_LOAD_P(void, value->voidptr_8);
    if (((void *) cursor) == GT_LOAD_P(void, value->voidptr_4))
    {
      return;
    }
    GT_STORE_P(value->ptr_8 , cursor + (-1));
    if ((-1) < ((s8) (*(cursor + (-1)))))
      break;
    if (((*(cursor + (-1))) & 0xc0) != 0)
    {
      return;
    }
  }

  return;
}
