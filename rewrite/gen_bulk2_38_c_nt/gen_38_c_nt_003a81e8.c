/* GT PSP EBOOT 0x003a81e8 - leaf helper */
#include "gen_bulk2_38_c_nt.h"

void gen_38_c_nt_003a81e8(u32 value, GenObj_38_c_nt_arg1_c76783 *object2)
{
  GenFrame_003a81e8 frame;
  frame.f_20 = object2->f_0;
  frame.f_18 = object2->f_8;
  frame.f_1c = object2->f_4;
  frame.f_14 = 0x3f800000;
  gen_callee_003567f0(value, &frame.f_20);
  return;
}
