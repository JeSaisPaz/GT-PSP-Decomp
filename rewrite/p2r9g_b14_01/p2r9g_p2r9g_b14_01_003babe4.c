/* GT PSP EBOOT 0x003babe4 - leaf helper */
#include "p2r9g_b14_01.h"
void p2r9g_p2r9g_b14_01_003babe4(s32 *object, s32 *object2)
{
  Frame_003babe4 frame;
  u8 *aux_ptr;
  s32 state;
  void *cursor;
  if (object != object2)
  {
    cursor = (void *) ((__INTPTR_TYPE__) (*object));
    while (1)
    {
      object = (s32 *) (((u8 *) object) + 16);
      if (((cursor + (-0xc)) != gen_arru8_00571298) && ((state = FUN_0035c804(cursor + (-4), 0xffffffff), state < 1)))
      {
        thunk_FUN_00331254(cursor + (-0xc), frame.slot_30);
      }
      if (object2 == object)
        break;
      cursor = (void *) ((__INTPTR_TYPE__) (*object));
    }

  }
  return;
}
