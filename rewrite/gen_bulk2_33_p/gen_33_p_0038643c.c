/* GT PSP EBOOT 0x0038643c - leaf helper */
#include "gen_bulk2_33_p.h"

GenVtObj_33_p_004ba328 *gen_33_p_0038643c(GenVtObj_33_p_004ba328 *object, s32 value2, u32 value3, u8 *object4, s32 value5)
{
  (void) value3;
  gen_callee_0038234c(object, value2, value3, value5);
  if (value5 != 0)
  {
    if (value5 == 1)
    {
      *((u8 *) (((void *) GT_LOAD_P(void, object->f_0)) + value2)) = *object4;
    }
    else
    {
      gen_callee_00375a88(((void *) GT_LOAD_P(void, object->f_0)) + value2, object4, value5);
    }
  }
  return object;
}
