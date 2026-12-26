/* GT PSP EBOOT 0x00408e08 - leaf helper */
#include "gen_bulk2_3d_p.h"

GenObj_3d_p_arg2_e0b47e *gen_3d_p_00408e08(GenObj_3d_p_arg0_626013 *value, void *value2, GenObj_3d_p_arg2_e0b47e *object3)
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
        GT_STORE_P(object3->f_0 , gen_tbl_004cbc90);
        gen_callee2_001f6280(((void *) object3) + 0x20, ((void *) value) + 0x20);
        gen_callee2_001f6280(((void *) object3) + 0x30, ((void *) value) + 0x30);
      }
      value = ((void *) value) + 0x40;
      object3 = ((void *) object3) + 0x40;
    }
    while (value != value2);
  }
  return object3;
}
