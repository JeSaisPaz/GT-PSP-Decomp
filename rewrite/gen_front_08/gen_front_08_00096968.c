/* GT PSP EBOOT 0x00096968 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00096968(GenObj_front_08_arg0_3307ed *object, GenObj_front_08_arg1_52cabd *value2, void *value3, u32 value4_word, u32 value5_word, u32 value6_word, u32 value7_word)
{
  u8 value4 = (u8) value4_word;
  u8 value5 = (u8) value5_word;
  u8 value6 = (u8) value6_word;
  u8 value7 = (u8) value7_word;
  GenObj_front_08_00096968_tmp *entry;
  entry = gen_callee_791920_00095e34(object);
  if (entry == 0)
  {
    return;
  }
  gen_callee_85fe51_00095ab0(GT_LOAD_P(GenObj_front_08_00096968_tmp, object->f_0), value2->f_20);
  GT_LOAD_P(GenObj_front_08_00096968_tmp, object->f_0)->f_74 = value2->f_2c;
  gen_callee_6fb838_000965bc(GT_LOAD_P(GenObj_front_08_00096968_tmp, object->f_0), value3);
  if (value6 == '\0')
  {
    entry = GT_LOAD_P(GenObj_front_08_00096968_tmp, object->f_0);
  }
  else
  {
    if (value5 != '\0')
    {
      gen_callee_1b44d7_002eddc8(value2->f_4, ((void *) GT_LOAD_P(GenObj_front_08_00096968_tmp, object->f_0)) + 0xb74, 0x800);
      GT_LOAD_P(GenObj_front_08_00096968_tmp, object->f_0)->f_b84 = value2->f_c;
      goto label_1;
    }
    entry = GT_LOAD_P(GenObj_front_08_00096968_tmp, object->f_0);
  }
  entry->f_b84 = 0;
  label_1:
  if (value7 != '\0')
  {
    gen_callee_1b44d7_002eddc8(value2->f_4, ((void *) GT_LOAD_P(GenObj_front_08_00096968_tmp, object->f_0)) + 0xb68, 0x10);
    GT_LOAD_P(GenObj_front_08_00096968_tmp, object->f_0)->f_b70 = value4;
    if (value5 == '\0')
    {
      gen_callee_1b44d7_002eddc8(value2->f_c, ((void *) GT_LOAD_P(GenObj_front_08_00096968_tmp, object->f_0)) + 0xb68, 8);
      return;
    }
  }

  return;
}
