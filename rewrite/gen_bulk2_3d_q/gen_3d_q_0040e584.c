/* GT PSP EBOOT 0x0040e584 - leaf helper */
#include "gen_bulk2_3d_q.h"

void *gen_3d_q_0040e584(GenObj_3d_q_arg0_2111a3 *value, void *value2)
{
  void *handle;
  void *handle2;
  handle = ((void *) value2) + 4;
  handle2 = GT_LOAD_P(void, value->f_4);
  if (handle != handle2)
  {
    gen_callee_00375bac(value2, handle, (s32) (((void *) handle2) - ((void *) handle)));
    handle2 = GT_LOAD_P(void, value->f_4);
  }
  GT_STORE_P(value->f_4 , ((void *) handle2) + (-4));
  return value2;
}
