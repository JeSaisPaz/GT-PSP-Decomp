/* GT PSP EBOOT 0x000f1ea0 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f1ea0(Arg0Object_ecb18d *value, u32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  LocalView_p2_b03_00_000f1ea0_tmp *object_ptr;
  (void) value2;
  FUN_000f2fc8(((void *) value) + 0x20, gt_ptr_from_u32(value2));
  for (object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f1ea0_tmp, value->ptr_4); object_ptr != 0; object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f1ea0_tmp, object_ptr->ptr_108))
  {
    FUN_000f3440(object_ptr, ((void *) value) + 0x20, value3);
  }

  return;
}
