/* GT PSP EBOOT 0x0009b010 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009b010(GenObj_front_08_arg0_ba0f8d *object, void *value2, GenObj_front_08_arg2_e30b33 *object3, GenObj_front_08_arg2_e30b33 *object4, u32 value5_word, u32 value6_word)
{
  u8 value5 = (u8) value5_word;
  u8 value6 = (u8) value6_word;
  GenObj_front_08_0009b010_tmp *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004be420);
  object->f_4 = object3->f_0;
  entry = GT_LOAD_P(GenObj_front_08_0009b010_tmp, object3->f_4);
  GT_STORE_P(object->f_8_ptr1 , entry);
  if (entry != 0)
  {
    entry->f_4 = entry->f_4 + 1;
  }
  object->f_c = object3->f_8;
  entry = GT_LOAD_P(GenObj_front_08_0009b010_tmp, object3->f_c);
  GT_STORE_P(object->f_10_ptr1 , entry);
  if (entry != 0)
  {
    entry->f_4 = entry->f_4 + 1;
  }
  object->f_14 = object4->f_0;
  entry = GT_LOAD_P(GenObj_front_08_0009b010_tmp, object4->f_4);
  GT_STORE_P(object->f_18_ptr1 , entry);
  if (entry != 0)
  {
    entry->f_4 = entry->f_4 + 1;
  }
  object->f_1c = object4->f_8;
  entry = GT_LOAD_P(GenObj_front_08_0009b010_tmp, object4->f_c);
  GT_STORE_P(object->f_20_ptr1 , entry);
  if (entry != 0)
  {
    entry->f_4 = entry->f_4 + 1;
  }
  entry = gen_callee_0c0786_0035e344(0x3c);
  gen_callee_79e11c_00324d34(entry);
  entry->f_2c = 0;
  entry->f_30 = 0;
  entry->f_34 = 0;
  entry->f_38 = 0;
  GT_STORE_P(object->f_24_ptr1 , entry);
  gen_callee_444d1e_000982c0(((void *) object) + 0x28, value2, object3, object4, value5, &object->f_24);
  gen_callee_9c09d9_0010ee08(((void *) object) + 0x30);
  if (value6 == '\0')
  {
    gen_callee_7eaff0_0010dd80(((void *) object) + 0x30, &object->f_24, object3, value2);
    return;
  }
  return;
}
