/* GT PSP EBOOT 0x003fc8dc - leaf helper */
#include "p2r9g_b15_00.h"
u32 p2r9g_p2r9g_b15_00_003fc8dc(s32 *object, void *value2, void *value3, u32 value4)
{
  Frame_003fc8dc frame;
  void *aux_ptr;
  u32 *temp_ptr;
  s32 state;
  u8 *cursor;
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_30)[0], (void *) value3);
  cursor = (u8 *) ((__INTPTR_TYPE__) (*object));
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_40)[0], (void *) (GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))))));
  if (value4 <= ((u32) ((u32 *) frame.slot_40)[0]))
  {
    ((u32 *) frame.slot_40)[0] = ((u32 *) frame.slot_40)[0] - value4;
    temp_ptr = (void *) frame.slot_30;
    if (((u32 *) frame.slot_40)[0] <= ((u32) ((__UINTPTR_TYPE__) value3)))
    {
      temp_ptr = (void *) frame.slot_40;
    }
    ((u32 *) frame.slot_30)[0] = *temp_ptr;
    do
    {
      aux_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) frame.slot_30)[0]);
      state = FUN_a961_fix2a431e_00332170(cursor + ((u32) ((u32 *) frame.slot_30)[0]), value2, value4);
      ((u32 *) frame.slot_30)[0] = ((s32) ((__INTPTR_TYPE__) aux_ptr)) - 1;
      if (state == 0)
      {
        return (u32) ((__UINTPTR_TYPE__) aux_ptr);
      }
    }
    while (((u32 *) frame.slot_30)[0] != 0xffffffff);
  }
  return 0xffffffff;
}
