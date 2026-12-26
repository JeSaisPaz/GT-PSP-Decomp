/* GT PSP EBOOT 0x003076e8 - leaf helper */
#include "gen_bulk2_2c_i.h"

void gen_2c_i_003076e8(GenObj_2c_i_arg0_7cdaae *object, u32 *object2)
{
  u32 word;
  gen_callee_00307630(object);
  if ((object2 != 0) && ((word = *object2, ((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18)) == 0x33627067)))
  {
    gen_callee_003071f8(object2, object2);
    GT_STORE_P(object->f_4 , object2);
    object->f_0 = 0;
  }
  return;
}
