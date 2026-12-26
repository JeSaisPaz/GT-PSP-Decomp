/* GT PSP EBOOT 0x00454cb8 - leaf helper */
#include "r8u_t25.h"

u32 r8u_t25_00454cb8(GenObj_t25_arg0_703dd1 *object)
{
  u32 result;
  result = GT_LOAD_FN(GenVfn_00454cb8_1, GT_LOAD_P(GenVt_00454cb8_object, object->f_0)->f_24)(object);
  return result;
}
