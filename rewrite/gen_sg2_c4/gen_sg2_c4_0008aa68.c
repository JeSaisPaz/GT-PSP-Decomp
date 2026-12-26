/* GT PSP EBOOT 0x0008aa68 - leaf helper */
#include "gen_sg2_c4.h"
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

void gen_sg2_c4_0008aa68(GenObj_sg2_c4_arg0_06ef4e *value)
{
  void *handle;
  void *handle2;
  GenObj_sg2_c4_0008aa68_tmp3 *entry;
  GenObj_sg2_c4_0008aa68_ptr *entry2;
  s32 offset;
  u8 *handle3;
  if (value->f_1d4 != '\0')
  {
    offset = 0;
    entry = (void *) value;
    do
    {
      handle = (void *) GT_LOAD_P(void, entry->f_1a0_ptr);
      offset = offset + 1;
      if (handle != 0)
      {
        gen_callee_bdd9ff_000a3548(handle);
        gen_callee_b738e8_00360654(handle);
        entry->f_1a0 = 0;
      }
      entry = ((void *) entry) + 4;
    }
    while (offset != 4);
    offset = 0;
    handle3 = (u8 *) 0x1b0;
    do
    {
      entry2 = (GenObj_sg2_c4_0008aa68_ptr *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value) + ((u32)(__INTPTR_TYPE__) handle3));
      handle = 0;
      do
      {
        handle2 = (void *) GT_LOAD_P(void, entry2->f_0_ptr);
        handle = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle) + 1);
        if (handle2 != 0)
        {
          gen_callee_f78ab7_000938b4(handle2);
          gen_callee_b738e8_00360654(handle2);
          entry2->f_0 = 0;
        }
        entry2 = ((void *) entry2) + 4;
      }
      while (handle != ((void *) 2));
      offset = offset + 1;
      handle3 = handle3 + 8;
    }
    while (offset != 4);
    if (value->f_184 == 0)
    {
      value->f_1d4 = 0;
    }
    else
    {
      gen_callee_f5e29f_0035dfc0(value->f_184);
      value->f_184_u32 = 0;
      value->f_1d4 = 0;
    }
  }
  return;
}
