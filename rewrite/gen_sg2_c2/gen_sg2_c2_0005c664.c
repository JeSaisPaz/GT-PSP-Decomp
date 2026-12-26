/* GT PSP EBOOT 0x0005c664 - leaf helper */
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

void gen_sg2_c2_0005c664(GenObj_sg2_c2_arg0_5bc84e *value, void *value2, s32 value3)
{
  GenObj_sg2_c2_0005c664_tmp *entry;
  GenObj_sg2_c2_0005c664_tmp2 *entry2;
  s32 state;
  entry2 = (GenObj_sg2_c2_0005c664_tmp2 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) value) + (((s32)(__INTPTR_TYPE__) value2) * 0x50))) + 0x4120);
  state = (s32) (*((s8 *)(__INTPTR_TYPE__) (((u32) (((u32)(__INTPTR_TYPE__) entry2) + ((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, entry2->f_24_ptr)))) + 4)));
  if (state == (-1))
  {
    entry = value2;
  }
  else
  {
    entry = (void *)(__INTPTR_TYPE__) state;
  }
  entry = (GenObj_sg2_c2_0005c664_tmp *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) value) + (((s32)(__INTPTR_TYPE__) entry) * 0x50))) + 0x4120);
  if (entry->f_18 == '\0')
  {
    *((u32 *)(__INTPTR_TYPE__) (((entry->f_1e * 0x188) + GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0005c664_1, value->f_3f50)->f_0) + 0x30)) = 0xffffffff;
  }
  state = (s32) (*((s8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) entry2) + value3)) + 4)));
  if (state == (-1))
  {
    entry = value2;
  }
  else
  {
    entry = (void *)(__INTPTR_TYPE__) state;
  }
  entry = (GenObj_sg2_c2_0005c664_tmp *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) value) + (((s32)(__INTPTR_TYPE__) entry) * 0x50))) + 0x4120);
  if (entry->f_18 == '\0')
  {
    *((s32 *)(__INTPTR_TYPE__) (((entry->f_1e * 0x188) + GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0005c664_1, value->f_3f50)->f_0) + 0x30)) = (s32)(__INTPTR_TYPE__) value2;
  }
  entry2->f_24 = value3;
  return;
}
