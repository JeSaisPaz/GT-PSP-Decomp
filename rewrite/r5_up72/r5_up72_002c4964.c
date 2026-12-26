/* GT PSP EBOOT 0x002c4964 - leaf helper */
#include "r5_up72.h"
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

u32 r5_up72_002c4964(u32 source, GenObj_up72_arg1_1180e7 *source_object)
{
  u32 flags;
  u32 bits;
  u32 masked_bits;
  u32 shifted_bits;
  (void) source;
  shifted_bits = gen_data_004fbed4;
  masked_bits = gen_data_004fbed0;
  bits = gen_data_004fbecc;
  flags = gen_data_004fbec8;
  source_object->f_10 = gen_data_004fbed8;
  source_object->f_0 = flags;
  source_object->f_4 = bits;
  source_object->f_8 = masked_bits;
  source_object->f_c = shifted_bits;
  return 1;
}
