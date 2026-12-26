/* GT PSP EBOOT 0x002594f4 - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_002594f4(R4uObj_002594f4_value *value)
{
  return (u8) (((u32) value->f_c) != r4u_data_004f2fdc);
}
