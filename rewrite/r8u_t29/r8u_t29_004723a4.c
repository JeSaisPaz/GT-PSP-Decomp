/* GT PSP EBOOT 0x004723a4 - leaf helper */
#include "r8u_t29.h"

GenObj_t29_arg0_9eba0d *r8u_t29_004723a4(GenObj_t29_arg0_9eba0d *object, void *value2, GenObj_t29_arg0_9eba0d *object3)
{
  s32 offset;
  offset = gen_callee_00331f60(value2);
  GT_STORE_P(object->f_0 , gen_arru8_005734a4);
  gen_callee_00471840(object, offset + (*((s32 *) (GT_LOAD_P(void, object3->f_0) + (-0xc)))));
  gen_callee_00471af8(object, value2, offset);
  gen_callee_00471d90(object, object3);
  return object;
}
