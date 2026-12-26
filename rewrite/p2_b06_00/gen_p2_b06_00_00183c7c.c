/* GT PSP EBOOT 0x00183c7c - leaf helper */
#include "p2_b06_00.h"
u32 gen_p2_b06_00_00183c7c(u32 value, u32 *object2)
{
  Frame_00183c7c frame;
  s32 state;
  s32 status;
  u32 *aux_ptr;
  u32 result;
  u64 call_result;
  GT_STORE_P(frame.slot_1c[0] , gen_arru8_00570fdc);
  state = FUN_0ed3_00183a74(value, frame.slot_1c);
  if (state == 0x101)
  {
    call_result = FUN_00373bf4(GT_LOAD_P(u8, frame.slot_1c[0]));
    result = gt_fpu_bits(FUN_0036dec8((s32) call_result, (s32) (((u64) call_result) >> 0x20)));
    *object2 = result;
  }
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((status = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), status < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_20);
  }
  return (u8) (state == 0x101);
}
