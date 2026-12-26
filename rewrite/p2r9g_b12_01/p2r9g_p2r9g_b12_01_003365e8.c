/* GT PSP EBOOT 0x003365e8 - leaf helper */
#include "p2r9g_b12_01.h"
void p2r9g_p2r9g_b12_01_003365e8(u32 value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8)
{
  Frame_003365e8 frame;
  FnPtr_003365e8_gen_ptr_005654f0 word;
  (void) value;
  frame.slot_1c = value2;
  frame.slot_18 = value3;
  frame.slot_14 = value4;
  frame.slot_10 = value5;
  frame.slot_c = value6;
  frame.slot_8 = value7;
  frame.slot_4 = value8;
  FUN_7570_00339f80(gen_arru8_004b163c, &frame.slot_1c, 2, 0);
  word = GT_LOAD_FN(FnPtr_003365e8_gen_ptr_005654f0, gen_ptr_005654f0);
  if (((u32) ((__UINTPTR_TYPE__) word)) != 0)
  {
    ((u32 (*)(void *, void *, u32)) gt_ptr_from_u32((u32) ((__UINTPTR_TYPE__) word)))(gen_arru8_004b163c, &frame.slot_1c, 0);
  }
  return;
}
