/* GT PSP EBOOT 0x00454a20 - leaf helper */
#include "r8u_t24.h"

u32 r8u_t24_00454a20(GenObj_t24_arg0_0f6291 *object)
{
  u32 result;
  result = GT_LOAD_FN(GenVfn_00454a20_1, GT_LOAD_P(GenVt_00454a20_object, object->f_0)->f_24)(object);
  return result;
}
