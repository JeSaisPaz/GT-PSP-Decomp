/* GT PSP EBOOT 0x000491c8 - leaf helper */
#include "g2m_b01.h"
void gen_g2m_b01_000491c8(u32 value, u32 value2, s32 value3, void *object4)
{
  (void) value;
  (void) value2;
  if (value3 < 1)
  {
    return;
  }
  fn_str_mcarthin_00048f78(gt_ptr_from_u32(value), value2, value3, object4);
  return;
}
