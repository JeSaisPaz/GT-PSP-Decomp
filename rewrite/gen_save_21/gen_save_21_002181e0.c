/* GT PSP EBOOT 0x002181e0 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_save_21_002181e0(u32 value, u32 value2, u32 value3, u32 value4)
{
  (void) value;
  return gt_ptr_from_u32(gen_callee_54f625_0032961c(value2, value3, value4));
}
