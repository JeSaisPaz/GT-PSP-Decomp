/* GT PSP EBOOT 0x003476b0 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_003476b0(GenObj_33_b_arg0_dcc0bc *object, GenObj_33_b_arg0_dcc0bc *object2, GenObj_33_b_arg0_dcc0bc *object3)
{
  object->f_0 = (((object3->f_c * object2->f_0) + (object2->f_c * object3->f_0)) - (object3->f_4 * object2->f_8)) + (object2->f_4 * object3->f_8);
  object->f_4 = (((object3->f_c * object2->f_4) + (object2->f_c * object3->f_4)) + (object3->f_0 * object2->f_8)) - (object2->f_0 * object3->f_8);
  object->f_8 = (((object2->f_0 * object3->f_4) - (object3->f_0 * object2->f_4)) + (object3->f_c * object2->f_8)) + (object2->f_c * object3->f_8);
  object->f_c = (((object2->f_c * object3->f_c) - (object2->f_0 * object3->f_0)) - (object2->f_4 * object3->f_4)) - (object2->f_8 * object3->f_8);
  return;
}
