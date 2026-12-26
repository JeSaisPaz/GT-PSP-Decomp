/* GT PSP EBOOT 0x00085a14 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00085a14(GenVtObj_front_08_004bd98c *object, u32 value2)
{
  GT_STORE_P(object->f_0 , gen_tbl_004bd950);
  GT_STORE_P(object->f_8 , gen_tbl_004bd98c);
  object->f_4 = 0;
  object->f_c = 0;
  object->f_10 = 0;
  object->f_14 = 0;
  object->f_18 = value2;
  gen_callee_9eab1e_003a5878(&object->f_c, 0x10);
  return;
}
