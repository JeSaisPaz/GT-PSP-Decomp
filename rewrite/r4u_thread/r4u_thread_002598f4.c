/* GT PSP EBOOT 0x002598f4 - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_002598f4(R4uObj_002598f4_value *value)
{
  return (u8) ((value->f_18 != 0) || (value->f_1c != 0));
}
