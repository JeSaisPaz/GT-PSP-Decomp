/* GT PSP EBOOT 0x003eccd0 - leaf helper */
#include "p2r9g_b15_00.h"
u32 *p2r9g_p2r9g_b15_00_003eccd0(Arg0Object_e295ef *value, u32 *object2, u32 *object3)
{
  Frame_003eccd0 frame;
  u32 *aux_ptr;
  s32 state;
  u32 *temp_ptr;
  LocalView_p2r9g_b15_00_003eccd0_ptr3 *object_ptr;
  LocalView_p2r9g_b15_00_003eccd0_ptr4 *item_ptr;
  s32 offset;
  u32 *call_ptr;
  s32 delta;
  state = ((s32) ((u32) ((value->s32_4 - ((s32) ((__INTPTR_TYPE__) object3))) >> 2) * 0x38e38e39u));
  object_ptr = (void *) object2;
  if (0 < state)
  {
    delta = 0;
    call_ptr = object3;
    do
    {
      offset = 4;
      temp_ptr = call_ptr;
      item_ptr = (void *) object_ptr;
      do
      {
        offset = offset + (-1);
        item_ptr->u32_0 = *temp_ptr;
        aux_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
        temp_ptr = (u32 *) (((u8 *) temp_ptr) + 8);
        item_ptr->u32_4 = *aux_ptr;
        item_ptr = ((void *) item_ptr) + 8;
      }
      while (offset != 0);
      temp_ptr = (u32 *) (((u8 *) call_ptr) + 32);
      delta = delta + 1;
      call_ptr = (u32 *) (((u8 *) call_ptr) + 36);
      object_ptr->u32_20 = *temp_ptr;
      object_ptr = ((void *) object_ptr) + 0x24;
    }
    while (delta != state);
  }
  FUN_003ecc8c(object_ptr, value->u32_4, frame.slot_20);
  value->u32_4 = value->s32_4 - ((((u8 *) object3) - ((u8 *) object2)) & 0xfffffffcU);
  return object2;
}
