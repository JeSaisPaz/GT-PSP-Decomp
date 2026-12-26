/* GT PSP EBOOT 0x0025d444 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_0025d444(s32 value, void *value2)
{
  void *cursor;
  cursor = r4u_callee2_00257c20(0xc, 4);
  if ((cursor + 8) != 0)
  {
    r4u_callee2_00257a78(cursor + 8, value2);
  }
  r4u_callee_00358078(cursor, value + 0x18);
  return;
}
