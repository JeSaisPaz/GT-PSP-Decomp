/* GT PSP EBOOT 0x00057fe0 - leaf helper */
#include "gen_sg2_chunk1.h"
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

u32 gen_sg2_chunk1_00057fe0(GenObj_sg2_chunk1_arg0_4a62a5 *object)
{
  s8 state;
  void *handle;
  s8 state2;
  GenObj_sg2_chunk1_00057fe0_tmp2 *entry;
  void *handle2;
  GenObj_sg2_chunk1_00057fe0_ptr *entry2;
  s32 result;
  entry = GT_LOAD_P(GenObj_sg2_chunk1_00057fe0_tmp2, object->f_0);
  entry2 = (void *) (((void *) entry) + 0x90);
  if (((u8) entry->f_18) != '\0')
  {
    entry2 = (void *) (((void *) entry) + 0x100);
  }
  if (entry->f_14 == '\0')
  {
    state2 = ((u8) entry->f_17);
    state = entry->f_15;
  }
  else
  {
    state2 = ((u8) entry->f_17);
    state = entry->f_15;
    if (state2 == '\0')
    {
      entry2 = (void *) (((void *) entry) + 0xc8);
      if (state == '\0')
      {
        entry2 = (void *) (((void *) entry) + 0xac);
      }
    }
    else
    {
      entry2 = (void *) (((void *) entry) + 0xe4);
    }
  }
  result = -1;
  if (state == '\0')
  {
    result = entry2->f_14;
  }
  if (state2 == '\0')
  {
    entry = gen_callee_c07b36_000d1da8(GT_LOAD_P(GenObj_sg2_chunk1_00057fe0_tmp2, entry->f_7c));
    handle2 = GT_LOAD_P(void, entry2->f_0);
    if (((s32) (__INTPTR_TYPE__) handle2) < ((s32) (__INTPTR_TYPE__) ((void *) entry)))
    {
      handle = handle2;
    }
    else
    {
      handle = entry;
    }
    if (handle2 != 0)
    {
      entry = handle;
    }
    gen_callee_3b9a2b_00061b98(GT_LOAD_P(s32, object->f_4), entry, entry2->f_4, entry2->f_8, entry2->f_c, entry2->f_10, entry2->f_18, result);
  }
  else
  {
    gen_callee_b56e03_00061a04(GT_LOAD_P(s32, object->f_4), entry2->f_4, entry2->f_8, entry2->f_c, entry2->f_10, entry2->f_18);
  }
  return 0;
}
