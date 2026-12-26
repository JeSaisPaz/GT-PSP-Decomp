/* GT PSP EBOOT 0x000974a8 - leaf helper */
#include "gen_sg2_c5.h"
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

void gen_sg2_c5_000974a8(GenObj_sg2_c5_arg0_f0b6db *value)
{
  GenFrame_000974a8 frame;
  GenObj_sg2_c5_000974a8_tmp *entry;
  void *handle;
  u32 offset;
  GenObj_sg2_c5_000974a8_tmp4 *handle2;
  GenObj_sg2_c5_000974a8_ptr *entry2;
  GenObj_sg2_c5_000974a8_tmp4 *state;
  entry = GT_LOAD_P(GenObj_sg2_c5_000974a8_tmp, value->f_20);
  if (entry != 0)
  {
    if (GT_LOAD_P(GenObj_sg2_c5_000974a8_ptr, entry->f_8) != 0)
    {
      handle2 = GT_LOAD_P(GenObj_sg2_c5_000974a8_tmp4, value->f_8e4);
      offset = (u32) GT_LOAD_P(GenObj_sg2_c5_000974a8_ptr, entry->f_8)->f_98;
      handle = (void *)(__INTPTR_TYPE__) (((u32) (((s32) (((s32)(__INTPTR_TYPE__) ((void *) handle2)) - value->f_8e0)) >> 5)));
      frame.f_14 = 0;
      if (offset < ((u32)(__INTPTR_TYPE__) handle))
      {
        gen_callee_21a18d_003a846c(&value->f_8e0, (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, value->f_8e0_ptr)) + (offset * 0x20)), handle2);
        entry = GT_LOAD_P(GenObj_sg2_c5_000974a8_tmp, value->f_20);
      }
      else
      {
        gen_callee_3a23cc_fix9de4e1_003a8714(&value->f_8e0, handle2, offset - ((s32)(__INTPTR_TYPE__) handle), frame.f_30);
        entry = GT_LOAD_P(GenObj_sg2_c5_000974a8_tmp, value->f_20);
      }
    }
    if (entry == 0)
    {
      entry = GT_LOAD_P(GenObj_sg2_c5_000974a8_tmp, value->f_30);
      goto label_1;
    }
    if (GT_LOAD_P(GenObj_sg2_c5_000974a8_ptr, entry->f_8) == 0)
    {
      entry = GT_LOAD_P(GenObj_sg2_c5_000974a8_tmp, value->f_30);
      goto label_1;
    }
    entry2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c5_000974a8_ptr, entry->f_8)->f_68_ptr1);
    if (entry2 != 0)
    {
      gen_callee_c9f45a_002f53dc(entry2->f_0, entry2, gen_tbl_00485a88, 0xe);
      GT_STORE_P(entry2->f_4_ptr2 , ((void *) value) + 0xb0c);
    }
  }
  entry = GT_LOAD_P(GenObj_sg2_c5_000974a8_tmp, value->f_30);
  label_1:
  if ((entry != 0) && ((entry2 = GT_LOAD_P(GenObj_sg2_c5_000974a8_ptr, entry->f_68), entry2 != 0)))
  {
    gen_callee_c76f54_002f53dc(entry2->f_0, entry2, 0, 0);
    GT_STORE_P(entry2->f_4_ptr2 , ((void *) value) + 0xb14);
  }

  entry = 0;
  handle = 0;
  do
  {
    state = (GenObj_sg2_c5_000974a8_tmp4 *)(__INTPTR_TYPE__) (*((s32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) value) + (((s32)(__INTPTR_TYPE__) handle) * 0x10))) + 0x40)));
    entry = (GenObj_sg2_c5_000974a8_tmp *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry) + 1);
    if ((state != 0) && ((entry2 = GT_LOAD_P(GenObj_sg2_c5_000974a8_ptr, state->f_68), entry2 != 0)))
    {
      gen_callee_c76f54_002f53dc(entry2->f_0, entry2, 0, 0);
    }
    handle = (void *)(__INTPTR_TYPE__) ((u32) (entry != 0));
  }
  while (entry != ((void *) 2));
  return;
}
