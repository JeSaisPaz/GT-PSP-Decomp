/* GT PSP EBOOT 0x00356344 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_33_retry_00356344(void)
{
  GenFrame_00356344 frame;
  s32 word;
  s32 offset;
  s32 *handle;
  gen_u8_0056a0f0 = 1;
  gen_callee_76509d_004769b0(0, 0x4000);
  gen_callee_f1640d_00332018(gen_arru32_00568e00, 0, 0x12f0);
  gen_data_00568e70 = 0x20;
  handle = gen_arrs32_00569048;
  gen_data_00568ec0 = 4;
  offset = 0xc0;
  gen_data_00568f3c = gen_data_004b220c;
  gen_data_00568e78 = 2;
  gen_data_00568ef8 = 1;
  gen_data_00568efc = 0;
  gen_data_00568e64 = 0;
  gen_data_00568ec4 = gen_data_004b220c;
  gen_data_00568f38 = 0;
  gen_data_00568e74 = 0;
  do
  {
    word = offset << 0x18;
    offset = offset + 1;
    *handle = word;
    handle = ((void *) handle) + 4;
  }
  while (offset != 0xcc);
  /* 0x56905d and 0x569055 lie inside the words the loop fills: same symbol, so the order holds. */
  ((u8 *) gen_arrs32_00569048)[0x15] = 0xff;
  ((u8 *) gen_arrs32_00569048)[0xd] = 1;
  gen_data_00569078 = 0;
  gen_data_0056907c = 0;
  gen_data_0056a0e0 = 0;
  gen_data_0056a0e4 = 0;
  gen_callee_8d1c18_00476c00(0, 0x1e0, 0x110);
  gen_callee_9e1c7c_00476c40(gen_arru8_00491980, 0, 0xffffffff, 0);
  gen_data_00568e2c = gen_callee_56f4a5_00476c30();
  gen_data_00568e28 = gen_callee_167d6b_00476c50();
  gen_data_00568e4c = 1;
  gen_callee_9157d9_00476ab0(gen_arru8_00568e00, gen_tbl_004b1774, 0x300, 0, 0);
  gen_data_00568e20 = 0;
  gen_data_00568e24 = 0;
  gen_callee_7a405a_00380b5c(0, gen_code_00356330, gen_arru8_00568e00);
  GT_STORE_P(frame.f_18 , gen_code_00356314);
  GT_STORE_P(frame.f_1c , gen_arru8_00568e00);
  GT_STORE_P(frame.f_14 , gen_arru8_00568e00);
  GT_STORE_P(frame.f_20 , gen_code_003562f8);
  gen_data_00568e30 = gen_callee_3eb3cc_00476c38(&frame.f_20);
  gen_callee_184dba_00352b70(gen_arru8_005690e0);
  offset = gen_data_00568e2c;
  if (((s32) gen_data_00568e2c) < 0)
  {
    offset = gen_data_00568e2c + 0x1fff;
  }
  gen_callee_46247d_00355c90(gen_arru8_00569e70, gen_data_00568e28, (offset >> 0xd) + (-1));
  return;
}
