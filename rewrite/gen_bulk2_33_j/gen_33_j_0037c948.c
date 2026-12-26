/* GT PSP EBOOT 0x0037c948 - leaf helper */
#include "gen_bulk2_33_j.h"

u32 gen_33_j_0037c948(u32 value, u16 *object2, u8 *object3, s32 value4)
{
  GenFrame_0037c948 frame;
  u16 *handle;
  u32 word;
  (void) value;
  handle = frame.f_10;
  if (object2 != 0)
  {
    handle = object2;
  }
  if (object3 == 0)
  {
    return 0;
  }
  word = 0xfffffffe;
  if (value4 != 0)
  {
    *handle = (u16) (*object3);
    word = 1;
    if ((*object3) == 0)
    {
      return 0;
    }
  }
  return word;
}
