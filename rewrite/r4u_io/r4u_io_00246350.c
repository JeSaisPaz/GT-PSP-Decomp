/* GT PSP EBOOT 0x00246350 - leaf helper */
#include "r4u_io.h"

u32 r4u_io_00246350(u32 value, s32 value2, R4uObj_00246350_object3 *object3)
{
  u32 result;
  R4uObj_00246350_ptr *entry;
  (void) value;
  result = 1000;
  if (0 < value2)
  {
    entry = GT_LOAD_P(R4uObj_00246350_ptr, object3->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aad38);
    }
    result = GT_LOAD_FN(R4uVfn_00246350_1, GT_LOAD_P(R4uVt_00246350_ptr, entry->f_0)->f_3c)(entry);
  }
  return sceKernelDelayThread(result);
}
