/* GT PSP EBOOT 0x0007d8a0 - leaf helper */
#include "gen_sg2_b4.h"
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

s32 fn_str_poscenter_0007d8a0(void *value)
{
  GenFrame_0007d8a0 frame;
  GT_PTR32(u8) *handle;
  u32 *handle2;
  s32 state;
  u8 *handle3;
  u8 *handle4;
  u8 *handle5;
  GenObj_sg2_b4_0007d8a0_ptr6 *entry;
  GenObj_sg2_b4_0007d8a0_ptr7 *entry2;
  u32 *handle6;
  s32 offset;
  handle6 = frame.f_60;
  handle = gen_tbl_00485898;
  handle2 = frame.f_60;
  do
  {
    entry2 = (void *) handle2;
    entry = (void *) handle;
    handle3 = GT_LOAD_P(void, entry->f_4);
    handle4 = GT_LOAD_P(void, entry->f_8);
    handle5 = GT_LOAD_P(void, entry->f_c);
    GT_STORE_P(entry2->f_0_ptr1 , GT_LOAD_P(void, entry->f_0));
    GT_STORE_P(entry2->f_4 , handle3);
    GT_STORE_P(entry2->f_8 , handle4);
    GT_STORE_P(entry2->f_c , handle5);
    handle3 = GT_LOAD_P(void, gen_ptr_004858c8);
    handle = ((void *) entry) + 0x10;
    handle2 = (void *) (&entry2->f_10_ptr1);
  }
  while (((void *) (((void *) entry) + 0x10)) != gen_tbl_004858c8);
  offset = 0;
  GT_STORE_P(entry2->f_14_ptr1 , GT_LOAD_P(void, entry->f_14));
  GT_STORE_P(entry2->f_10 , handle3);
  while (1)
  {
    handle6 = (u32 *) (((u8 *) handle6) + 4);
    state = gen_callee_7be7b2_003778c4(value, frame.f_60[0]);
    if (state == 0)
    {
      return offset;
    }
    offset = offset + 1;
    if (offset == 0xe)
      break;
    frame.f_60[0] = *handle6;
  }

  return -1;
}
