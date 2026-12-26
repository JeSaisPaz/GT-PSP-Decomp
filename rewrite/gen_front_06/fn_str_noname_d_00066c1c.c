/* GT PSP EBOOT 0x00066c1c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_noname_d_00066c1c(GenObj_front_06_arg0_d09ad3 *object, s8 *object2, u32 value3)
{
  GenObj_front_06_00066c1c_ptr *entry;
  s32 offset;
  GT_STORE_P(object->f_0 , gen_tbl_004bb710);
  gen_callee_a49ba2_0038fa24(((void *) object) + 4, object);
  object->f_1c = value3;
  object->f_20 = 0;
  gen_callee_c0cefe_000787a0(((void *) object) + 0x64, object);
  offset = 0;
  entry = (void *) object;
  do
  {
    offset = offset + 1;
    entry->f_10 = 0;
    entry = ((void *) entry) + 4;
  }
  while (offset != 3);
  offset = 0;
  entry = (void *) object;
  do
  {
    offset = offset + 1;
    entry->f_24 = 0;
    entry = ((void *) entry) + 4;
  }
  while (offset != 8);
  if ((object2 == 0) || ((*object2) == '\0'))
  {
    gen_callee_140fe2_00333640(((void *) object) + 0x44, gen_str_0049b65c, gen_data_004dee28);
    gen_data_004dee28 = gen_data_004dee28 + 1;
  }
  else
  {
    gen_callee_aa5a2e_00378830(((void *) object) + 0x44, object2, 0x1f);
    object->f_63 = 0;
  }
  return;
}
