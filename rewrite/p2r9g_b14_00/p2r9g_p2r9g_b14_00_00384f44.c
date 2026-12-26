/* GT PSP EBOOT 0x00384f44 - leaf helper */
#include "p2r9g_b14_00.h"
void p2r9g_p2r9g_b14_00_00384f44(s32 *object, s32 *object2)
{
  Frame_00384f44 frame;
  u8 *cursor;
  void *scan_ptr;
  scan_ptr = (void *) ((__INTPTR_TYPE__) (*object2));
  if ((*((s32 *) (scan_ptr + (-4)))) < 0)
  {
    cursor = (void *) FUN_003814dc(scan_ptr + (-0xc), frame.slot_20, 0);
  }
  else
  {
    cursor = scan_ptr;
    if ((cursor + (-0xc)) != gen_arru8_00570fd0)
    {
      thunk_FUN_0035c804(cursor + (-4), 1);
    }
  }
  *object = (s32) ((__INTPTR_TYPE__) cursor);
  return;
}
