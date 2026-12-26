/* GT PSP EBOOT 0x00316338 - leaf helper */
#include "gen_bulk2_2c_l.h"

GenObj_2c_l_arg0_08e47e *gen_2c_l_00316338(GenObj_2c_l_arg0_08e47e *object, s32 value2, GenObj_2c_l_arg2_cd63f9 *object3)
{
  GenObj_2c_l_00316338_ptr *entry;
  GenObj_2c_l_00316338_tmp *entry2;
  u32 word;
  gen_callee_003162ac(object);
  gen_callee_003160b4(object);
  entry = gen_callee_0035e344(0x20);
  entry->f_0 = 0;
  entry->f_4 = 0;
  gen_callee_00330da8(((void *) entry) + 8);
  entry->f_10 = object->f_0;
  entry2 = GT_LOAD_P(GenObj_2c_l_00316338_tmp, object->f_4);
  GT_STORE_P(entry->f_14 , entry2);
  if (entry2 != 0)
  {
    entry2->f_4 = entry2->f_4 + 1;
  }
  word = object3->f_0;
  entry->f_1c = object3->f_4;
  entry->f_18 = word;
  gen_callee_0031b1c4(value2 + 0x2c, entry);
  gen_callee3_00324c74(value2);
  return object;
}
