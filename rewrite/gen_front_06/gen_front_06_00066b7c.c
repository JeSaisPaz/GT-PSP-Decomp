/* GT PSP EBOOT 0x00066b7c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_00066b7c(GenObj_front_06_arg0_aaa402 *object)
{
  s32 word;
  s32 *handle;
  s32 offset;
  object->f_20 = 0;
  (void) word;
  offset = 0;
  while (1)
  {
    GT_LOAD_FN(GenVfn_00066b7c_1, GT_LOAD_P(GenVt_00066b7c_object, object->f_0)->f_8)(object, offset, 0);
    if ((offset + 1) == 3)
      break;
    (void) word;
    offset = offset + 1;
  }

  if (object->f_1c != 0)
  {
    handle = gen_callee_618d66_000672f4(gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x1c))));
    offset = object->f_1c;
    if (((void *) object) == handle)
    {
      gen_callee_833f07_000672e8(offset, 0);
      offset = object->f_1c;
    }
    gen_callee_e4af1d_00067d00(offset, ((void *) object) + 4);
  }
  return gen_callee_378625_000675a4(((void *) object) + 4);
}
