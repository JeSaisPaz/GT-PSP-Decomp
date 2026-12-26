/* GT PSP EBOOT 0x0040cee8 - leaf helper */
#include "gen_bulk2_3d_q.h"

GenObj_3d_q_arg2_4d3af9 *gen_3d_q_0040cee8(GenObj_3d_q_arg0_afed93 *value, void *value2, GenObj_3d_q_arg2_4d3af9 *object3)
{
  u32 word;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  if (value != value2)
  {
    do
    {
      if (object3 != 0)
      {
        word = value->f_8;
        fvalue2 = value->f_c;
        fvalue = value->f_10;
        fvalue4 = value->f_14;
        fvalue3 = value->f_18;
        fvalue5 = value->f_1c;
        object3->f_4 = value->f_4;
        object3->f_8 = word;
        object3->f_c = fvalue2;
        object3->f_10 = fvalue;
        object3->f_14 = fvalue4;
        object3->f_18 = fvalue3;
        object3->f_1c = fvalue5;
        GT_STORE_P(object3->f_0 , gen_tbl_004cbf88);
        gen_callee_0016018c(((void *) object3) + 0x20, ((void *) value) + 0x20);
        object3->f_30 = value->f_30;
        gen_callee_0016018c(((void *) object3) + 0x40, ((void *) value) + 0x40);
        object3->f_50 = value->f_50;
      }
      value = ((void *) value) + 0x60;
      object3 = ((void *) object3) + 0x60;
    }
    while (value != value2);
  }
  return object3;
}
