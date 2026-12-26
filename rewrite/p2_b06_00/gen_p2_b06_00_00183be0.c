/* GT PSP EBOOT 0x00183be0 - leaf helper */
#include "p2_b06_00.h"
u32 gen_p2_b06_00_00183be0(u32 value, u32 *object2)
{
  Frame_00183be0 frame;
  s32 state;
  u32 result;
  s32 status;
  u32 *aux_ptr;
  GT_STORE_P(frame.slot_1c[0] , gen_arru8_00570fdc);
  state = FUN_0ed3_00183a74(value, frame.slot_1c);
  if (state == 0x101)
  {
    result = FUN_00373bfc(GT_LOAD_P(u8, frame.slot_1c[0]));
    *object2 = result;
  }
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((status = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), status < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_20);
  }
  return (u8) (state == 0x101);
}
