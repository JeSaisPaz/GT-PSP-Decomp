/* GT PSP EBOOT 0x0009f794 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_08_0009f794(s32 value)
{
  return gen_callee_b9c4f8_000a66c8(gt_ptr_from_u32(value + 0x270));
}
