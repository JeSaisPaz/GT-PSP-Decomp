/* GT PSP EBOOT 0x0027cbec - leaf helper */
#include "p2_b09_00.h"
void fn_str_hmethodobject_0027cbec(void *value, u32 value2, s32 value3, u32 value4)
{
  Frame_0027cbec frame;
  Vtable_0027cbec_tmp *object_ptr;
  (void) value2;
  if (value3 == 0)
  {
    FUN_0027cbac(frame.slot_1c, value2);
    if (GT_LOAD_P(LocalView_p2_b09_00_NestedView_0027cbec_1, frame.slot_1c[0]) == 0)
    {
      FUN_00257b7c(gen_str_004ad538);
    }
    if (((LocalView_p2_b09_00_NestedView_0027cbec_1 *) (((u8 *) GT_LOAD_P(LocalView_p2_b09_00_NestedView_0027cbec_1, frame.slot_1c[0])) + 0x14)) != value)
    {
      FUN_56a5_00257ad8(value, GT_LOAD_P(LocalView_p2_b09_00_NestedView_0027cbec_1, frame.slot_1c[0])->u32_14);
    }
    FUN_002579ec(frame.slot_1c);
  }
  else
    if (value3 == 1)
  {
    FUN_0027cbac(&frame.slot_20, value2);
    if (GT_LOAD_P(LocalView_p2_b09_00_0027cbec_obj1, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_004ad538);
    }
    object_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2_b09_00_0027cbec_obj1, frame.slot_20)))[0]);
    GT_LOAD_FN(Vcall_0027cbec_1, object_ptr->ptr_e8)(GT_LOAD_P(LocalView_p2_b09_00_0027cbec_obj1, frame.slot_20), value4);
    FUN_002579ec(&frame.slot_20);
  }
  return;
}
