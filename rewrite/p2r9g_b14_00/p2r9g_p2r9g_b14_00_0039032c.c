/* GT PSP EBOOT 0x0039032c - leaf helper */
#include "p2r9g_b14_00.h"
void p2r9g_p2r9g_b14_00_0039032c(s32 *object, s32 *object2)
{
  Frame_0039032c frame;
  u8 *cursor;
  void *scan_ptr;
  scan_ptr = (void *) ((__INTPTR_TYPE__) (*object2));
  if ((*((s32 *) (scan_ptr + (-4)))) < 0)
  {
    cursor = (void *) FUN_00390288(scan_ptr + (-0xc), frame.slot_20, 0);
  }
  else
  {
    cursor = scan_ptr;
    if ((cursor + (-0xc)) != gen_arru8_00571298)
    {
      thunk_FUN_0035c804(cursor + (-4), 1);
    }
  }
  *object = (s32) ((__INTPTR_TYPE__) cursor);
  return;
}
