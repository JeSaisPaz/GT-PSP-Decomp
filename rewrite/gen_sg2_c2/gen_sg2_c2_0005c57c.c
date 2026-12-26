/* GT PSP EBOOT 0x0005c57c - leaf helper */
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

void gen_sg2_c2_0005c57c(GenObj_sg2_c2_arg0_3eb610 *object, u32 value2, s32 value3, void *value4)
{
  GenFrame_0005c57c frame;
  GenObj_sg2_c2_0005c57c_tmp *entry;
  s32 offset;
  entry = (GenObj_sg2_c2_0005c57c_tmp *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c2_GenObjNest_0005c57c_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c2_0005c57c_tmp, object->f_0)) + ((value3 * 0x50))))) + 0x4120);
  if (entry->f_18 == '\0')
  {
    *((u32 *)(__INTPTR_TYPE__) (((entry->f_1e * 0x188) + GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0005c57c_2, GT_LOAD_P(GenObj_sg2_c2_0005c57c_tmp, object->f_0)->f_3f50)->f_0) + 0x2c)) = value2;
    offset = gen_callee_575e13_000935c8();
    entry = (GenObj_sg2_c2_0005c57c_tmp *)(__INTPTR_TYPE__) (((u8 *) __builtin_alloca((offset + 0x1eU) & 0xfffffff0) - (u8 *) frame.f_30));
    gen_callee_f6b914_fix60ff94_000935d0(value4, ((u32)(__INTPTR_TYPE__) frame.f_30) + ((u32)(__INTPTR_TYPE__) entry));
    gen_callee_574142_fix16e32b_000d3658(GT_LOAD_P(GenObj_sg2_c2_0005c57c_tmp, object->f_0)->f_5ac, value2, value3, ((u32)(__INTPTR_TYPE__) frame.f_30) + ((u32)(__INTPTR_TYPE__) entry), offset);
  }
  return;
}
