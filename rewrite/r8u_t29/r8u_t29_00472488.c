/* GT PSP EBOOT 0x00472488 - leaf helper */
#include "r8u_t29.h"

GenObj_t29_arg0_9eba0d *r8u_t29_00472488(GenObj_t29_arg0_9eba0d *object, s32 value2_word, GenObj_t29_arg0_9eba0d *object3)
{
  s8 value2 = (s8) value2_word;
  GT_STORE_P(object->f_0 , gen_arru8_005734a4);
  gen_callee_00471840(object, (*((s32 *) (GT_LOAD_P(void, object3->f_0) + (-0xc)))) + 1);
  gen_callee_0047198c(object, 1, (s32) value2);
  gen_callee_00471d90(object, object3);
  return object;
}
