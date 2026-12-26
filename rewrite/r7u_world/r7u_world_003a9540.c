/* GT PSP EBOOT 0x003a9540 - leaf helper */
#include "r7u_world.h"

extern void r7u_callee_00099e18(u32 value);

void r7u_world_003a9540(R7uObj_003a9540_value *value)
{
  r7u_callee_00099e18(value->f_4);
  return;
}
