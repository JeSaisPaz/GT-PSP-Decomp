/* GT PSP EBOOT 0x002c2658 - leaf helper */
#include "r5_up103.h"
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

void r5_up103_002c2658(GenObj_up103_arg0_5e197c *source_object)
{
  callee_00324dcc(((void *) source_object) + 8);
  callee_00324d34(((void *) source_object) + 0x30);
  callee_002c246c(((void *) source_object) + 0x460);
  source_object->f_25b1 = 0;
  source_object->f_25b2 = 0;
  source_object->f_25a4 = GenBitsF32((u32) 0x3f800000);
  source_object->f_25b3 = 0;
  source_object->f_259c = GenBitsF32((u32) 0x3f800000);
  source_object->f_2598 = 0;
  source_object->f_25a0 = 0;
  source_object->f_25a8 = 0;
  source_object->f_25ac = 0;
  source_object->f_25b0 = 0;
  source_object->f_25b4 = 0;
  source_object->f_25b8 = 0;
  source_object->f_25bc = 0;
  callee_00438c64(((void *) source_object) + 0x25c0, ((void *) source_object) + 0x6a00, 2);
  source_object->f_25e0 = 0xffffffff;
  source_object->f_25dc = 0;
  source_object->f_25e4 = 0;
  callee_00332018(((void *) source_object) + 0x5c, 0, 0x400);
  source_object->f_4 = 0;
  source_object->f_0 = 0;
  return;
}
