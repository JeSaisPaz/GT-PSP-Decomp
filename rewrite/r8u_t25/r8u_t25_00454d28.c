/* GT PSP EBOOT 0x00454d28 - leaf helper */
#include "r8u_t25.h"

u32 r8u_t25_00454d28(GenObj_t25_arg0_389567 *object)
{
  u32 result;
  result = GT_LOAD_FN(GenVfn_00454d28_1, GT_LOAD_P(GenVt_00454d28_object, object->f_0)->f_28)(object);
  return result;
}
