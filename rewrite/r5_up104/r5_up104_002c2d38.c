/* GT PSP EBOOT 0x002c2d38 - leaf helper */
#include "r5_up104.h"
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

void r5_up104_002c2d38(void)
{
  GenFrame_002c2d38 frame;
  s32 outcome;
  u32 computed;
  GenObj_up104_002c2d38_ptr *node;
  s32 byte_position;
  byte_position = 0;
  outcome = callee_004161b8(gen_arru8_004fbd74);
  computed = callee_003274d8(0x80, outcome * 0x27680);
  callee_00327760(gen_arrs32_004fbd58, computed, outcome * 0x27680, 0x27680);
  node = (void *) gen_arru32_004fbd90;
  do
  {
    node->f_c = 1;
    byte_position = byte_position + 1;
    node->f_d = 0;
    node->f_14 = 0;
    node->f_10 = 0;
    node->f_18 = 0;
    computed = callee_0035e344(0x2c);
    callee_9f8771_00324d34(computed);
    node->f_4 = computed;
    computed = callee_0035e344(0x2c);
    callee_9f8771_00324d34(computed);
    node->f_8 = computed;
    GT_STORE_P(frame.f_38 , (GenCode ) (gen_func_002c3edc));
    frame.f_40 = 0;
    frame.f_3c = 0x3000;
    GT_STORE_P(frame.f_34 , node);
    computed = callee_0031792c(&frame.f_38, &frame.f_40, 0, 0);
    node->f_0 = computed;
    node = ((void *) node) + 0x1c;
  }
  while (byte_position != 6);
  return;
}
