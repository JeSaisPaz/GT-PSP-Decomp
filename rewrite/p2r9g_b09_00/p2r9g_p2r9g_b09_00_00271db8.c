/* GT PSP EBOOT 0x00271db8 - leaf helper */
#include "p2r9g_b09_00.h"
void p2r9g_p2r9g_b09_00_00271db8(Arg0Object_c58012 *object)
{
  Frame_00271db8 frame;
  s32 offset;
  void *aux_ptr;
  void *temp_ptr;
  u32 *call_ptr;
  s32 delta;
  void *cursor;
  void *scan_ptr;
  delta = object->s32_4;
  cursor = (void *) GT_LOAD_P(void, object->voidptr_0);
  scan_ptr = (void *) ((__INTPTR_TYPE__) (((u32) (((s32) (delta - ((s32) ((__INTPTR_TYPE__) cursor)))) >> 2))));
  if (1 < ((s32) (__INTPTR_TYPE__) scan_ptr))
  {
    scan_ptr = scan_ptr + (-1);
    GT_STORE_P(frame.slot_28[0] , (void *) gen_arru8_00570fdc);
    if (scan_ptr != 0)
    {
      delta = 0;
      while (1)
      {
        offset = delta * 4;
        delta = delta + 1;
        FUN_70d5_00385054(frame.slot_28, (*((s32 *) (cursor + offset))) + 4);
        if (((u32) ((__UINTPTR_TYPE__) scan_ptr)) == ((u32) delta))
          break;
        if (delta < 1)
        {
          cursor = (void *) GT_LOAD_P(void, object->voidptr_0);
        }
        else
        {
          fn_str_basic_string_append_003ead1c(frame.slot_28, gen_arru8_004acdd0, 2);
          cursor = (void *) GT_LOAD_P(void, object->voidptr_0);
        }
      }

      delta = object->s32_4;
    }
    FUN_00265654(frame.slot_2c, frame.slot_28);
    FUN_0026623c(delta + (-4), frame.slot_2c);
    FUN_00265d68(frame.slot_2c);
    call_ptr = (void *) (GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc));
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_28[0]), gen_arru32_00570fd0))
    {
      FUN_0038142c(call_ptr, frame.slot_30);
    }
  }
  return;
}
