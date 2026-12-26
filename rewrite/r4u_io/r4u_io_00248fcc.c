/* GT PSP EBOOT 0x00248fcc - draw or measure one text line, by character count (0x0024a634) or not */
#include "r4u_io.h"

u32 r4u_io_00248fcc(void *object, const s8 *object2, u32 value3, s8 value4, u8 value5)
{
  if (value4 == '\0')
    return r4u_callee_0024a58c(object, object2, value5);
  else
    return r4u_callee_0024a634(object, object2, value3, value5);
}
