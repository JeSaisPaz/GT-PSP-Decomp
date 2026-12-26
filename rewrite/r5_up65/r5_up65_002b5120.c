/* GT PSP EBOOT 0x002b5120 - leaf helper */
#include "r5_up65.h"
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

void r5_up65_002b5120(GenObj_up65_arg0_b293d0 *object, GenObj_up65_arg1_cd63f9 *object2)
{
  u32 word;
  u32 word2;
  word = object2->f_4;
  object->f_0 = object2->f_0;
  object->f_4 = word;
  word2 = object2->f_0;
  object->f_c = object2->f_4;
  object->f_8 = word2;
  return;
}
