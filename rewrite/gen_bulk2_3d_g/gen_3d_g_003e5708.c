/* GT PSP EBOOT 0x003e5708 - leaf helper */
#include "gen_bulk2_3d_g.h"

void *gen_3d_g_003e5708(void *value, GenObj_3d_g_arg1_addeb4 *object2)
{
  GenFrame_003e5708 frame;
  GenObj_3d_g_003e5708_ptr *entry;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  fvalue2 = object2->f_c;
  fvalue = object2->f_0;
  fvalue4 = object2->f_4;
  fvalue3 = object2->f_8;
  entry = gen_callee_00257c20(0x20, 4);
  gen_callee_00257828(entry);
  GT_STORE_P(entry->f_0 , gen_tbl_004c9db0);
  entry->f_1c = fvalue2;
  entry->f_14 = fvalue4;
  entry->f_18 = fvalue3;
  entry->f_10 = fvalue;
  GT_STORE_P(frame.f_40 , entry);
  gen_callee_00257ab8(frame.f_3c, &frame.f_40);
  entry = gen_callee_00257c20(0x18, 4);
  gen_callee_00272acc(entry);
  GT_STORE_P(entry->f_0 , gen_tbl_004b2ed0);
  gen_callee_00297764(&entry->f_14, frame.f_3c);
  entry->f_c = 0;
  GT_STORE_P(frame.f_38 , entry);
  gen_callee_00272ab4(frame.f_34, &frame.f_38);
  gen_callee_002579ec(frame.f_3c);
  gen_callee2_00297764(value, frame.f_34);
  gen_callee_002579ec(frame.f_34);
  return value;
}
