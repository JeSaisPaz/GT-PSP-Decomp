/* GT PSP EBOOT 0x002a5960 - leaf helper */
#include "r5_up56.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void r5_up56_002a5960(GenObj_up56_arg0_a5415c *source_object, void *object2)
{
  GT_STORE_P(source_object->f_0 , gen_tbl_004d1358);
  callee_0026de28(((void *) source_object) + 4, object2);
  source_object->f_1c = 0;
  GT_STORE_P(source_object->f_18 , &source_object->f_c);
  source_object->f_c = 0;
  source_object->f_10 = 0;
  GT_STORE_P(source_object->f_14 , &source_object->f_c);
  GT_STORE_P(source_object->f_30 , &source_object->f_24);
  source_object->f_24 = 0;
  source_object->f_34 = 0;
  source_object->f_28 = 0;
  GT_STORE_P(source_object->f_2c , &source_object->f_24);
  source_object->f_38 = 0;
  source_object->f_40 = 0;
  source_object->f_3c = 0;
  return;
}
