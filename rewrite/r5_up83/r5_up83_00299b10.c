/* GT PSP EBOOT 0x00299b10 - leaf helper */
#include "r5_up83.h"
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

void r5_up83_00299b10(GenObj_up83_arg0_2661fc *source_object)
{
  callee_00257828(source_object);
  GT_STORE_P(source_object->f_0 , gen_tbl_004d08c0);
  GT_STORE_P(source_object->f_1c , &source_object->f_10);
  source_object->f_20 = 0;
  source_object->f_10 = 0;
  source_object->f_14 = 0;
  GT_STORE_P(source_object->f_18 , &source_object->f_10);
  GT_STORE_P(source_object->f_28 , (void *) (&source_object->f_24));
  GT_STORE_P(source_object->f_24_ptr1 , (void *) (&source_object->f_24));
  GT_STORE_P(source_object->f_2c_ptr1 , (void *) (&source_object->f_2c));
  GT_STORE_P(source_object->f_30 , (void *) (&source_object->f_2c));
  callee_e2f505_00272ab4((GenObj_up83_arg0_2661fc *) (((u8 *) source_object) + 52), gen_arrs32_004f2ed8);
  callee_e2f505_00272ab4((GenObj_up83_arg0_2661fc *) (((u8 *) source_object) + 56), gen_arrs32_004f2ed8);
  callee_e2f505_00272ab4((GenObj_up83_arg0_2661fc *) (((u8 *) source_object) + 60), gen_arrs32_004f2ed8);
  callee_e2f505_00272ab4((GenObj_up83_arg0_2661fc *) (((u8 *) source_object) + 64), gen_arrs32_004f2ed8);
  GT_STORE_P(source_object->f_48 , gen_arru8_00570fdc);
  GT_STORE_P(source_object->f_44 , gen_arru8_00570fdc);
  callee_00324dcc((GenObj_up83_arg0_2661fc *) (((u8 *) source_object) + 76));
  callee_00294a70((GenObj_up83_arg0_2661fc *) (((u8 *) source_object) + 116));
  callee_00294a70((GenObj_up83_arg0_2661fc *) (((u8 *) source_object) + 120));
  source_object->f_7c = 0;
  return;
}
