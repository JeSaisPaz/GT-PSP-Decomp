/* GT PSP EBOOT 0x003eaed0 - leaf helper */
#include "gen_bulk2_3d_h.h"

GenObj_3d_h_arg0_9eba0d *gen_3d_h_003eaed0(GenObj_3d_h_arg0_9eba0d *object, void *value2, GenObj_3d_h_arg0_9eba0d *object3)
{
  s32 offset;
  offset = gen_callee_00331f60(value2);
  GT_STORE_P(object->f_0 , gen_arru8_00570fdc);
  gen_callee_003824ec(object, offset + (*((s32 *) (((void *) GT_LOAD_P(void, object3->f_0)) + (-0xc)))));
  gen_callee_003ead1c(object, value2, offset);
  gen_callee_00385054(object, object3);
  return object;
}
