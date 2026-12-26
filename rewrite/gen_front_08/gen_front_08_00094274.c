/* GT PSP EBOOT 0x00094274 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00094274(s32 value)
{
  return gen_callee_a94f18_00093788(gt_ptr_from_u32(value + 0x20));
}
