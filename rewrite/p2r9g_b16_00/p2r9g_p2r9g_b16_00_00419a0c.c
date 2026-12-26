/* GT PSP EBOOT 0x00419a0c - leaf helper */
#include "p2r9g_b16_00.h"
void p2r9g_p2r9g_b16_00_00419a0c(s32 *object, s32 *object2)
{
  Frame_00419a0c frame;
  u8 *aux_ptr;
  u32 *temp_ptr;
  void *cursor;
  while (object != object2)
  {
    FUN_4202_002579ec((s32 *) (((u8 *) object) + 4));
    cursor = (void *) ((__INTPTR_TYPE__) (*object));
    object = (s32 *) (((u8 *) object) + 8);
    temp_ptr = cursor + (-0xc);
    if ((temp_ptr != gen_arru32_00570fd0) && ((cursor = (void *) FUN_8419_0035c804(cursor + (-4), 0xffffffff), ((s32) ((__INTPTR_TYPE__) cursor)) < 1)))
    {
      FUN_0038142c(temp_ptr, frame.slot_30);
    }
  }

  return;
}
