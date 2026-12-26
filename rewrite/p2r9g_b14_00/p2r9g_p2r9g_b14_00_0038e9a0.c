/* GT PSP EBOOT 0x0038e9a0 - leaf helper */
#include "p2r9g_b14_00.h"
void p2r9g_p2r9g_b14_00_0038e9a0(void *value, s32 value2)
{
  Frame_0038e9a0 frame;
  u8 word;
  LocalView_p2r9g_b14_00_0038e9a0_ptr *object_ptr;
  void *cursor;
  void *aux_ptr;
  void *scan_ptr;
  scan_ptr = (void *) ((__INTPTR_TYPE__) (((s32) (value2 - ((s32) ((__INTPTR_TYPE__) value)))) >> 3));
  if (1 < ((s32) ((__INTPTR_TYPE__) scan_ptr)))
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) (scan_ptr + (-2)))) / 2));
    object_ptr = (((s32) ((__INTPTR_TYPE__) aux_ptr)) * 8) + value;
    cursor = 0;
    do
    {
      frame.slot_30 = object_ptr->u32_0;
      frame.slot_2c = object_ptr->u32_4;
      object_ptr = ((void *) object_ptr) + (-8);
      FUN_0038e850(value, ((u8 *) aux_ptr) - ((u8 *) cursor), scan_ptr, &frame.slot_30);
      word = aux_ptr != cursor;
      cursor = cursor + 1;
    }
    while (word);
  }
  return;
}
