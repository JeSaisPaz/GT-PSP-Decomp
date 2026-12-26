/* GT PSP EBOOT 0x0033a7fc - leaf helper */
#include "gen_bulk2_2c_t.h"

void gen_2c_t_0033a7fc(GenObj_2c_t_arg1_10c14f *object, GenObj_2c_t_arg1_10c14f *object2)
{
  u8 word;
  u8 word2;
  u16 word3;
  u16 word4;
  u32 word5;
  u32 word6;
  u32 word7;
  u32 word8;
  u32 word9;
  u32 word10;
  u32 word11;
  u32 word12;
  u32 word13;
  u32 word14;
  word3 = object2->f_2;
  word = object2->f_4;
  word2 = object2->f_5;
  word8 = object2->f_8;
  word10 = object2->f_c;
  word4 = object2->f_10;
  object->f_0 = object2->f_0;
  object->f_2 = word3;
  object->f_4 = word;
  object->f_5 = word2;
  object->f_8 = word8;
  object->f_c = word10;
  object->f_10 = word4;
  gen_callee_0033b7cc(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object))))))))))))) + 0x12, ((void *) object2) + 0x12);
  word13 = object2->f_4c;
  word14 = object2->f_30;
  word5 = object2->f_34;
  word6 = object2->f_38;
  word7 = object2->f_3c;
  word9 = object2->f_40;
  word11 = object2->f_44;
  word12 = object2->f_28;
  object->f_48 = object2->f_48;
  object->f_4c = word13;
  object->f_28 = word12;
  object->f_30 = word14;
  object->f_34 = word5;
  object->f_38 = word6;
  object->f_3c = word7;
  object->f_40 = word9;
  object->f_44 = word11;
  return;
}
