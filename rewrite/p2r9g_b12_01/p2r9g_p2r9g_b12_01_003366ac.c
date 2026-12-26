/* GT PSP EBOOT 0x003366ac - leaf helper */
#include "p2r9g_b12_01.h"
void p2r9g_p2r9g_b12_01_003366ac(u32 value, u32 value2)
{
  FnPtr_003366ac_gen_ptr_005654ec word;
  FUN_00339f80(value, value2, 1, 0);
  word = GT_LOAD_FN(FnPtr_003366ac_gen_ptr_005654ec, gen_ptr_005654ec);
  if (((u32) ((__UINTPTR_TYPE__) word)) == 0)
  {
    return;
  }
  ((u32 (*)(u32, u32, u32)) gt_ptr_from_u32((u32) ((__UINTPTR_TYPE__) word)))(value, value2, 0);
  return;
}
