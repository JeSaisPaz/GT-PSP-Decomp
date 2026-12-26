/* GT PSP EBOOT 0x002a9510 - leaf helper */
#include "r5u_core.h"

void r5u_core_002a9510(R5uObj_002a9510_value *value)
{
  s32 offset;
  r5u_callee_002a8e40(value, 0);
  sceKernelDeleteLwMutex(((void *) value) + 0x84);
  r5u_callee_004305a8(((void *) value) + 0x68, value->f_70);
  if ((value != 0) && ((offset = 0x1a, ((void *) value) != (((void *) value) + 0x68))))
  {
    value = ((void *) value) + 0x64;
    do
    {
      offset = offset + (-1);
      r5u_callee_00265d68(value);
      value = ((void *) value) + (-4);
    }
    while (offset != 0);
  }
  return;
}
