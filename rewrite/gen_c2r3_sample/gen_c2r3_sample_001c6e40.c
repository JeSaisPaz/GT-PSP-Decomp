/* GT PSP EBOOT 0x001c6e40 - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *gen_c2r3_sample_001c6e40(GenObj_c2r3_sample_arg0_80c865 *value, u32 value2)
{
  gen_callee_001fe244(value, value2);
  gen_callee_003eb1a8(&value->f_12c, value->f_12c, value->f_130);
  gen_callee_003eb1a8(&value->f_138, value->f_138, value->f_13c);
  gen_callee_003fddfc(&value->f_144, value->f_144, value->f_148);
  return gt_ptr_from_u32(gen_callee_003fddfc(&value->f_150, value->f_150, value->f_154));
}
