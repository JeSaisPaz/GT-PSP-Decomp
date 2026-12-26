/* GT PSP EBOOT 0x002bf030 - leaf helper */
#include "r5_up117.h"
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

void *r5_up117_002bf030(GenObj_up117_arg0_e15915 *source_object)
{
  source_object->f_0 = 0x53423031;
  source_object->f_15 = 0;
  source_object->f_14 = 1;
  source_object->f_8 = 0xffffffff;
  source_object->f_4 = 0xffffffff;
  source_object->f_c = 0;
  source_object->f_10 = 0;
  source_object->f_17 = 0;
  source_object->f_16 = 0;
  callee_00332018(((void *) source_object) + 0x18, 0, 0x80);
  return callee_00332018(((void *) source_object) + 0x98, 0, 0x80);
}
