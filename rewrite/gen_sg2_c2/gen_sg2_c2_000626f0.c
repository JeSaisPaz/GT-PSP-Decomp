/* GT PSP EBOOT 0x000626f0 - leaf helper */
#include "gen_sg2_c2.h"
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

u32 *gen_sg2_c2_000626f0(GenObj_sg2_c2_arg0_5b1a53 *object, GenObj_sg2_c2_arg1_4776e2 *object2)
{
  u32 word;
  u32 word2;
  u32 word3;
  u32 word4;
  object->f_0 = object2->f_0;
  object->f_4 = object2->f_4;
  object->f_8 = object2->f_8;
  object->f_9 = object2->f_9;
  object->f_a = object2->f_a;
  object->f_b = object2->f_b;
  word = object2->f_c;
  object->f_14 = object2->f_10;
  object->f_10 = word;
  object->f_18 = object2->f_14;
  gen_callee_e5cf48_00332018((u32 *) (((u8 *) object) + 0x22), 0, 0x11);
  word4 = object2->f_1c;
  word2 = object2->f_20;
  word3 = object2->f_24;
  object->f_22 = object2->f_18;
  object->f_26 = word4;
  object->f_2a = word2;
  object->f_2e = word3;
  object->f_1c_u8 = 0;
  object->f_1d = 0;
  object->f_1e = 0;
  object->f_1f = 0;
  object->f_1c = object2->f_28;
  gen_callee_65709b_00332018(&object->f_20, 0xffffffff, 2);
  object->f_20 = object2->f_2c;
  object->f_21 = object2->f_2d;
  return ((void *) object2) + 0x30;
}
