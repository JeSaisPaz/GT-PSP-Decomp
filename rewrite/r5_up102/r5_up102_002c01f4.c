/* GT PSP EBOOT 0x002c01f4 - leaf helper */
#include "r5_up102.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void *r5_up102_002c01f4(GenObj_up102_arg0_5a5b94 *object)
{
  u32 result;
  object->f_10 = GenBitsF32((u32) 0x40400000);
  object->f_5 = 0;
  object->f_0 = 0;
  object->f_8 = 0xffffffff;
  object->f_4 = 0;
  object->f_c = GenBitsF32((u32) 0x3f800000);
  result = gen_callee_d05519_0031acc8();
  gen_callee_9afdbc_0031ade0(((void *) object) + 0x14, result);
  gen_callee_e59dad_002bee7c(((void *) object) + 0x9dc);
  return gen_callee_0b6754_002bf0ac(((void *) object) + 0xc94);
}
