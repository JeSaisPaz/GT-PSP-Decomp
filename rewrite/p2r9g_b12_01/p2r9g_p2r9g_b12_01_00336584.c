/* GT PSP EBOOT 0x00336584 - leaf helper */
#include "p2r9g_b12_01.h"
void p2r9g_p2r9g_b12_01_00336584(u32 value, u32 value2)
{
  FnPtr_00336584_gen_ptr_005654f0 word;
  FUN_00339f80(value, value2, 2, 1);
  word = GT_LOAD_FN(FnPtr_00336584_gen_ptr_005654f0, gen_ptr_005654f0);
  if (((u32) ((__UINTPTR_TYPE__) word)) == 0)
  {
    return;
  }
  ((u32 (*)(u32, u32, u32)) gt_ptr_from_u32((u32) ((__UINTPTR_TYPE__) word)))(value, value2, 1);
  return;
}
