/* GT PSP EBOOT 0x003411a0 - reset all state fields and sub-buffers of the base object */
#include "gen_bulk2_33_a_nt.h"

void gen_33_a_nt_003411a0(GenObj_33_a_nt_arg0_2759dd *object)
{
  u8 *base = (u8 *)object;
  gen_callee_00304840(object);
  GT_STORE_P(object->f_0 , gen_tbl_004d69a0);
  object->f_c0 = 0xffffffff;
  object->f_ad = 0;
  object->f_b0 = 0;
  object->f_b4 = 0;
  object->f_b6 = 0;
  object->f_b7 = 0;
  object->f_b8 = 0;
  object->f_b9 = 0;
  object->f_ba = 0;
  object->f_bc = 0;
  object->f_c4 = 0;
  object->f_c8 = 0;
  gen_callee_00328350(base + 0xcc);
  gen_callee_00324dcc(base + 0x12c);
  gen_callee_0033ab80(base + 0x154);
  gen_callee2_00332018(base + 0x454, 0, 0x200);
  gen_callee2_00332018(base + 0x654, 0, 0x200);
  gen_callee2_00332018(base + 0x854, 0, 0x80);
  object->f_8d4 = 0x80;
  object->f_8d8 = 0;
  gen_callee_0033b75c((void *)(base + 0x8dc), base + 0xcc);
  object->f_910 = 0;
  object->f_914 = 0;
  object->f_93c = 0xffffffff;
  object->f_918 = 0;
  object->f_91c = 0;
  object->f_920 = 0;
  object->f_924 = 0;
  object->f_928 = 0;
  object->f_92c = 0;
  object->f_930 = 0;
  object->f_934 = 0;
  object->f_936 = 0;
  object->f_938 = 0;
  object->f_940 = 0;
  object->f_944 = 0;
  object->f_988 = 0;
  object->f_98c = 0;
  gen_callee_0033ba98(base + 0xbb8);
  gen_data_00565500 = 0;
  gen_data_005654fc = 0;
  gen_callee_0033bf98(object);
  return;
}
