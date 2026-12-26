/* GT PSP EBOOT 0x00418cd0 - leaf helper */
#include "gen_bulk2_3d_t.h"

u32 gen_3d_t_00418cd0(u32 value, s32 *object2, u16 *object3)
{
  s32 *handle;
  u32 word;
  (void) value;
  handle = gen_callee_00418c84(gt_ptr_from_u32(value), gt_u32_from_ptr(object2), object3);
  word = 1;
  if ((object2 == handle) || (((s32) ((u32) (*object3))) < (*handle)))
  {
    word = 0;
  }
  return word;
}
