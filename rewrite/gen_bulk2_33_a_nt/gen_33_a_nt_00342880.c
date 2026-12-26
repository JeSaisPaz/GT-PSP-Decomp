/* GT PSP EBOOT 0x00342880 - release the stored optional handle when it is active */
#include "gen_bulk2_33_a_nt.h"

void gen_33_a_nt_00342880(GenObj_33_a_nt_arg0_5b9dfe *object)
{
  if ((s32)-1 < object->f_4898)
  {
    gen_callee_00476ee8((u32)object->f_4898);
    object->f_4898_u32 = 0xffffffff;
  }
  return;
}
