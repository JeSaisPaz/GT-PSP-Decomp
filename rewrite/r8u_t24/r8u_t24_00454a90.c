/* GT PSP EBOOT 0x00454a90 - leaf helper */
#include "r8u_t24.h"

u32 r8u_t24_00454a90(GenObj_t24_arg0_6a08d2 *object)
{
  u32 result;
  result = GT_LOAD_FN(GenVfn_00454a90_1, GT_LOAD_P(GenVt_00454a90_object, object->f_0)->f_28)(object);
  return result;
}
