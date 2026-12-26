/* GT PSP EBOOT 0x0009fbac - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009fbac(GenObj_front_08_arg0_6216ce *value, u32 value2, u32 *object3, u32 *object4)
{
  u32 result;
  (void) value2;
  if (value->f_18 == 0)
  {
    *object4 = 0;
    *object3 = 0;
    return 0;
  }
  result = gen_callee_e759e3_001404f8(value->f_18, value2, object3, object4);
  return result;
}
