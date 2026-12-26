/* GT PSP EBOOT 0x002e3dbc - leaf helper */
#include "gen_bulk2_2c_e.h"

void gen_2c_e_002e3dbc(GenObj_2c_e_arg0_840626 *value, GenObj_2c_e_arg1_71e436 *value2)
{
  GenFrame_002e3dbc frame;
  GenObj_2c_e_002e3dbc_tmp *entry;
  frame.f_4c = value2->f_4;
  frame.f_3c = value2->f_c;
  entry = ((void *) value) + ((frame.f_4c >> 0x18) * 6);
  frame.f_44 = (u32) entry->f_39;
  frame.f_40 = value2->f_8;
  frame.f_48 = (s32) (*((s16 *) (((((u32) entry->f_38) * 2) + GT_LOAD_P(void, value->f_10)) + 0xa8)));
  frame.f_50 = 0;
  gen_callee_002e38e8(value, &frame.f_50);
  return;
}
