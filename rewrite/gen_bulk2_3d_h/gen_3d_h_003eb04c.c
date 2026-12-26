/* GT PSP EBOOT 0x003eb04c - leaf helper */
#include "gen_bulk2_3d_h.h"

void *gen_3d_h_003eb04c(GenObj_3d_h_arg0_b293d0 *object, u32 value2, GenObj_3d_h_arg2_cd63f9 *object3)
{
  u32 word;
  u32 word2;
  word2 = object3->f_0;
  word = object3->f_4;
  object->f_0 = value2;
  object->f_8 = word;
  object->f_4 = word2;
  object->f_c = 0;
  return gt_ptr_from_u32(gen_callee_003eb030(object));
}
