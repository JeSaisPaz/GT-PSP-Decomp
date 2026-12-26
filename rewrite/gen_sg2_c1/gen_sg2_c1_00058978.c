/* GT PSP EBOOT 0x00058978 - leaf helper */
#include "gen_sg2_c1.h"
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

void gen_sg2_c1_00058978(GenObj_sg2_c1_arg0_2d4781 *object, s32 value2, u32 value3)
{
  GenObj_sg2_c1_00058978_tmp *handle;
  s32 state;
  GenObj_sg2_c1_00058978_tmp *entry;
  entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00058978_1, object->f_0)->f_0_ptr) + (value2 * 0x188);
  state = entry->f_1c;
  if ((state == (-1)) || (((u8) entry->f_15) != '\0'))
  {
    gen_callee_7ca11e_00059d1c(entry, value3);
    return;
  }
  entry = gen_callee_d7440a_0005a4d0(GT_LOAD_P(u32, object->f_4), state);
  if (((u32) (((s32)(__INTPTR_TYPE__) ((void *) entry)) - 4)) < 2)
  {
    gen_callee_abf7ee_0005ac8c(GT_LOAD_P(u32, object->f_4), state, value3);
    return;
  }
  gen_callee_6b0c8d_0005ac80(GT_LOAD_P(u32, object->f_4), state, value3);
  return;
}
