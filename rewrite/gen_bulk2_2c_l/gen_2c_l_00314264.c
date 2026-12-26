/* GT PSP EBOOT 0x00314264 - leaf helper */
#include "gen_bulk2_2c_l.h"

void gen_2c_l_00314264(GenObj_2c_l_arg0_16a271 *object, GenObj_2c_l_arg1_cd63f9 *object2)
{
  u32 word;
  GenObj_2c_l_arg1_cd63f9 *entry;
  s32 offset;
  gen_callee_00322ad4(object);
  GT_STORE_P(object->f_0 , gen_tbl_004d5270);
  gen_callee_00324d34(((void *) object) + 0x182c);
  object->f_1858 = 0;
  entry = (void *) (&object->f_1864);
  word = object2->f_0;
  offset = 2;
  object->f_1860 = object2->f_4;
  object->f_185c = word;
  do
  {
    offset = offset + (-1);
    entry->f_0 = 0;
    entry->f_4 = 0;
    entry = ((void *) entry) + 8;
  }
  while (offset != 0);
  object->f_28 = 1;
  object->f_1874 = 0;
  object->f_1868 = ((u32) object->f_1860) >> 1;
  object->f_1870 = ((u32) object->f_1860) >> 1;
  object->f_186c = object->f_185c + object->f_1868;
  object->f_1864 = object->f_185c;
  return;
}
