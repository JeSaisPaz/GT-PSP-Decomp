/* GT PSP EBOOT 0x003f0c70 - leaf helper */
#include "gen_bulk2_3d_j.h"

GenObj_3d_j_arg2_47db68 *gen_3d_j_003f0c70(GenObj_3d_j_arg0_09c4d0 *value, void *value2, GenObj_3d_j_arg2_47db68 *object3)
{
  u32 word;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 word5;
  u32 word6;
  if (value != value2)
  {
    do
    {
      if (object3 != 0)
      {
        word3 = value->f_c;
        word2 = value->f_10;
        word = value->f_8;
        word5 = value->f_14;
        word4 = value->f_18;
        word6 = value->f_1c;
        object3->f_4 = value->f_4;
        object3->f_8 = word;
        object3->f_c = GenBitsF32(word3);
        object3->f_10 = GenBitsF32(word2);
        object3->f_14 = GenBitsF32(word5);
        object3->f_18 = GenBitsF32(word4);
        object3->f_1c = GenBitsF32(word6);
        word = value->f_24;
        word2 = value->f_20;
        GT_STORE_P(object3->f_0 , gen_tbl_004ca6e0);
        object3->f_20 = GenBitsF32(word2);
        object3->f_24 = GenBitsF32(word);
      }
      value = ((void *) value) + 0x28;
      object3 = ((void *) object3) + 0x28;
    }
    while (value != value2);
  }
  return object3;
}
