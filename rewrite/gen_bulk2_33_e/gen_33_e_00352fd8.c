/* GT PSP EBOOT 0x00352fd8 - leaf helper */
#include "gen_bulk2_33_e.h"
#include "../include/gt_fpu.h"

void gen_33_e_00352fd8(GenObj_33_e_arg0_af4f39 *object)
{
  GenFrame_00352fd8 frame;
  frame.f_50 = object->f_0;
  frame.f_18 = object->f_2c;
  frame.f_4c = object->f_10;
  frame.f_48 = object->f_20;
  frame.f_40 = object->f_4;
  frame.f_3c = object->f_14;
  frame.f_38 = object->f_24;
  frame.f_30 = object->f_8;
  frame.f_2c = object->f_18;
  frame.f_28 = object->f_28;
  frame.f_20 = object->f_c;
  frame.f_1c = object->f_1c;
  frame.f_14 = gt_fpu_bits(gen_data_004b21c0);
  frame.f_44 = 0;
  frame.f_34 = 0;
  frame.f_24 = 0;
  gen_callee_003526bc(&frame.f_50);
  return;
}
