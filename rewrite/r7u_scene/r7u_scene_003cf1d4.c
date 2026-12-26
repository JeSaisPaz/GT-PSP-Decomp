/* GT PSP EBOOT 0x003cf1d4 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003cf1d4(u32 value, R7uObj_003cf1d4_value2 *value2)
{
  (void) value;
  r7u_callee_003cf1c0(gt_ptr_from_u32(value), value2);
  if (value2 != 0)
  {
    *((u32 *) (GT_LOAD_P(void, value2->f_68) + 0x28)) = (*((u32 *) (GT_LOAD_P(void, value2->f_68) + 0x28))) | 2;
  }
  return;
}
