/* GT PSP EBOOT 0x003074cc - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_003074cc(GenObj_2c_i_arg0_31e67e *object, u32 value2, u32 value3, u32 value4)
{
  u32 result;
  result = 0;
  if ((object->f_0 == 0) && (object->f_4 != 0))
  {
    result = gen_callee_00307448(gt_ptr_from_u32(object->f_4), value2, value3, value4);
  }
  return result;
}
