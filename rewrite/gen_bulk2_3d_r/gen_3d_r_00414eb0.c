/* GT PSP EBOOT 0x00414eb0 - leaf helper */
#include "gen_bulk2_3d_r.h"

void *gen_3d_r_00414eb0(GenObj_3d_r_arg0_b293d0 *object, u32 value2, GenObj_3d_r_arg2_cd63f9 *object3)
{
  u32 word;
  u32 word2;
  word2 = object3->f_0;
  word = object3->f_4;
  object->f_0 = value2;
  object->f_8 = word;
  object->f_4 = word2;
  object->f_c = 0;
  return gt_ptr_from_u32(gen_callee_00414e94(object));
}
