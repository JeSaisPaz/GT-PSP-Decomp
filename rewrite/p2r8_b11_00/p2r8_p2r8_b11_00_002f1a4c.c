/* GT PSP EBOOT 0x002f1a4c - leaf helper */
#include "p2r8_b11_00.h"
void p2r8_p2r8_b11_00_002f1a4c(Arg0Object_2d3949 *value, s32 value2, void *value3, s32 value4, void *value5)
{
  Frame_002f1a4c frame;
  s16 state;
  LocalView_p2r8_b11_00_002f1a4c_tmp *object_ptr;
  void *aux_ptr;
  s16 status;
  object_ptr = (LocalView_p2r8_b11_00_002f1a4c_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r8_b11_00_002f1a4c_tmp, value->ptr_9c)) + (value2 * 0x80));
  state = object_ptr->s16_8;
  aux_ptr = (value2 * 0x18) + value5;
  if ((-1) < state)
  {
    FUN_0043_0034a734(frame.slot_70, value3);
    p2r8_p2r8_b11_00_002f1a4c(value, (s32) state, (void *) frame.slot_70, value4, value5);
  }
  FUN_002f1830(value3, aux_ptr, ((void *) object_ptr) + 0x40, (void *) (((u8 *) aux_ptr) + 0xc), object_ptr->u8_c);
  FUN_3c4d_00375bac((value2 * 0x40) + value4, value3, 0x40);
  status = object_ptr->s16_6;
  if ((-1) < status)
  {
    FUN_0043_0034a734(frame.slot_b0, value3);
    p2r8_p2r8_b11_00_002f1a4c(value, (s32) status, (void *) frame.slot_b0, value4, value5);
  }
  return;
}
