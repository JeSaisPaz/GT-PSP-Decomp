/* GT PSP EBOOT 0x003911fc - leaf helper */
#include "p2r8_b14_00.h"
void p2r8_p2r8_b14_00_003911fc(Arg0Object_8c0040 *object, u32 value2)
{
  Frame_003911fc frame;
  s32 state;
  u8 *cursor;
  u32 offset;
  u32 *aux_ptr;
  cursor = GT_LOAD_P(void, object->voidptr_0);
  if (((*((u32 *) (cursor + (-8)))) != value2) || (0 < (*((s32 *) (cursor + (-4))))))
  {
    offset = *((u32 *) (cursor + (-0xc)));
    if (value2 < offset)
    {
      value2 = offset;
    }
    cursor = FUN_00390288(cursor + (-0xc), frame.slot_20, value2 - offset);
    aux_ptr = GT_LOAD_P(void, object->voidptr_0) + (-0xc);
    if ((aux_ptr != gen_arru32_00571298) && ((state = FUN_643a_0035c804(GT_LOAD_P(void, object->voidptr_0) + (-4), 0xffffffff), state < 1)))
    {
      thunk_FUN_182d_00331254(aux_ptr, frame.slot_20);
    }
    GT_STORE_P(object->ptr_0 , cursor);
  }
  return;
}
