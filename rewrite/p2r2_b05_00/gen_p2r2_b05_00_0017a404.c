/* GT PSP EBOOT 0x0017a404 - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_0017a404(u32 value)
{
  LocalView_p2r2_b05_00_0017a404_tmp *object_ptr;
  object_ptr = FUN_7699_001b94dc(value);
  if (object_ptr == 0)
  {
    return;
  }
  object_ptr->u32_148 = value;
  return;
}
