/* GT PSP EBOOT 0x0038825c - leaf helper */
#include "gen_bulk2_33_p.h"

void gen_33_p_0038825c(void *value)
{
  GenFrame_0038825c frame;
  GenObj_33_p_0038825c_ptr *entry;
  entry = gen_callee_00257c20(0x38, 4);
  gen_callee_00265b3c(frame.f_20, gen_str_00495748);
  gen_callee_0024e660(entry, frame.f_20);
  gen_callee_00265d68(frame.f_20);
  GT_STORE_P(entry->f_0 , gen_tbl_004b3f98);
  GT_STORE_P(frame.f_1c[0] , entry);
  gen_callee_0024eab0(value, frame.f_1c);
  return;
}
