/* GT PSP EBOOT 0x003f1ac0 - leaf helper */
#include "gen_bulk2_3d_j.h"

void *gen_3d_j_003f1ac0(GenObj_3d_j_arg0_b293d0 *object, u32 value2, GenObj_3d_j_arg2_cd63f9 *object3)
{
  u32 word;
  u32 word2;
  word2 = object3->f_0;
  word = object3->f_4;
  object->f_0 = value2;
  object->f_8 = word;
  object->f_4 = word2;
  object->f_c = 0;
  return gt_ptr_from_u32(gen_callee_003f1a9c(object));
}
