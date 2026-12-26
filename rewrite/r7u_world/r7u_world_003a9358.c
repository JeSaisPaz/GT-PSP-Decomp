/* GT PSP EBOOT 0x003a9358 - leaf helper */
#include "r7u_world.h"

void r7u_world_003a9358(u32 value, R7uObj_003a9358_value2 *value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  if (GT_LOAD_P(void, value2->f_28) != 0)
  {
    r7u_callee3_00360654(GT_LOAD_P(void, value2->f_28));
  }
  GT_STORE_P(value2->f_28 , 0);
  sceKernelDeleteLwMutex(value2);
  r7u_callee3_00360654(value2);
  return;
}
