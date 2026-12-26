/* GT PSP EBOOT 0x000ed288 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u64 r2_rem_000ed288_op(u32 *object)
{
  GenFrame_000ed288 frame;
  *object = 0;
  GT_STORE_P(frame.f_30 , (void *) gen_func_003b4d54);
  frame.f_2c = 0;
  return gen_callee_4fd019_003b4d60(((void *) object) + 4, ((void *) object) + 20, &frame.f_30);
}
