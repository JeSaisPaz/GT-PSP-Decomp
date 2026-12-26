/* GT PSP EBOOT 0x0035e344 - operator new: malloc, retry through the new handler, else throw bad_alloc */
#include "p2r9g_b13_00.h"
void *p2r9g_p2r9g_b13_00_0035e344(s32 value)
{
  LocalView_p2r9g_b13_00_0035e344_ptr *object_ptr;
  s32 size;
  u32 block;
  size = 1;
  if (value != 0)
  {
    size = value;
  }
  block = FUN_00331da0(size);
  while (block == 0)
  {
    if (GT_LOAD_P(void, gen_ptr_0056e1b4) == 0)
    {
      object_ptr = (void *) FUN_0035de98(4);
      GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d7e58);
      FUN_0035e498(object_ptr, gen_tbl_004d7e34, (u32) ((__UINTPTR_TYPE__) FUN_0035e40c));
      return 0;
    }
    ((FnPtr_0035e344_gen_ptr_0056e1b4) ((__INTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_0056e1b4)))();
    block = FUN_00331da0(size);
  }
  return (void *) ((__INTPTR_TYPE__) block);
}
