/* GT PSP EBOOT 0x00326cdc - leaf helper */
#include "p2r9g_b12_00.h"
Arg0Object_e1de2a *p2r9g_p2r9g_b12_00_00326cdc(Arg0Object_e1de2a *value, Arg0Object_e1de2a *value2)
{
  Frame_00326cdc frame;
  u32 word;
  LocalView_p2r9g_b12_00_00326cdc_ptr *object_ptr;
  u32 *aux_ptr;
  u32 *temp_ptr;
  aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_4);
  temp_ptr = (void *) GT_LOAD_P(void, value2->voidptr_4);
  GT_STORE_P(frame.slot_c[0] , (LocalView_p2r9g_b12_00_00326cdc_ptr *) ((__INTPTR_TYPE__) ((value->s32_8 - ((s32) ((__INTPTR_TYPE__) aux_ptr))) >> 2)));
  frame.slot_10 = (value2->s32_8 - ((s32) ((__INTPTR_TYPE__) temp_ptr))) >> 2;
  object_ptr = (void *) frame.slot_c;
  if (frame.slot_10 < ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b12_00_00326cdc_ptr, frame.slot_c[0]))))
  {
    object_ptr = (void *) (&frame.slot_10);
  }
  object_ptr = (LocalView_p2r9g_b12_00_00326cdc_ptr *) (((u8 *) aux_ptr) + (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b12_00_00326cdc_ptr, object_ptr->ptr_0))) * 4));
  for (; ((void *) aux_ptr) < ((void *) object_ptr); aux_ptr = (u32 *) (((u8 *) aux_ptr) + 4))
  {
    word = *temp_ptr;
    temp_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
    *aux_ptr = (*aux_ptr) & (~word);
  }

  return value;
}
