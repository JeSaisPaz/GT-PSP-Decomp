/* GT PSP EBOOT 0x002b3190 - leaf helper */
#include "p3_alclean_04.h"
void p3al_p3_alclean_04_002b3190(u32 value, u32 value2)
{
  Frame_002b3190 frame;
  void *aux_ptr;
  fn_str_mdeclvalue_002b3054(frame.slot_18, value);
  aux_ptr = GT_LOAD_P(u8, frame.slot_18[0]);
  fn_str_mdeclvalue_002b3004(&frame.slot_1c, value);
  FUN_002727ec(value2, gen_str_004b0280, aux_ptr, GT_LOAD_P(u8, frame.slot_1c));
  if ((GT_LOAD_P(u8, frame.slot_1c) + (-0xc)) != gen_arru8_00570fd0)
  {
    if (gt_gen_xadd_0035c804(GT_LOAD_P(u8, frame.slot_1c) + (-4), 0xffffffff) < 1)
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c) + (-0xc), frame.slot_1f);
    }
  }
  if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_18[0]), gen_arru8_00570fd0))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_18[0]) + (-0xc), &frame.slot_20);
  }
  return;
}
