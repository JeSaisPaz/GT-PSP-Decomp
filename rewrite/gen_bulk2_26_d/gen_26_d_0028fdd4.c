/* GT PSP EBOOT 0x0028fdd4 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 gen_26_d_0028fdd4(GenObj_26_d_arg0_cf9720 *object)
{
  GenFrame_0028fdd4 frame;
  s32 *handle;
  handle = &object->f_20;
  GT_LOAD_FN(GenVfn_0028fdd4_1, GT_LOAD_P(GenVt_0028fdd4_object, object->f_0)->f_11c)(object);
  gen_callee_002911b8(frame.f_20, 0);
  if (handle != frame.f_20)
  {
    gen_callee2_00257ad8(handle, frame.f_20[0]);
  }
  if (((void *) (((void *) object) + 0x1c)) != handle)
  {
    gen_callee_00257ad8(((void *) object) + 0x1c, object->f_20);
  }
  gen_callee2_002579ec(frame.f_20);
  object->f_18 = 2;
  object->f_14 = 0;
  return 1;
}
