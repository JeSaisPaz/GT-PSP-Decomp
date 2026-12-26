/* GT PSP EBOOT 0x00373b04 - leaf helper */
#include "p2_b13_01.h"
u32 gen_p2_b13_01_00373b04(void)
{
  u32 result;
  LocalView_p2_b13_01_00373b04_tmp2 *object_ptr;
  u32 word;
  s32 offset;
  u32 value;
  LocalView_p2_b13_01_00373b04_ptr *item_ptr;
  FUN_00331530(6);
  value = 1;
  FUN_00373654(1);
  result = sceKernelCpuSuspendIntr();
  object_ptr = fn_str_getmodreent_00375e68();
  item_ptr = GT_LOAD_P(void, object_ptr->voidptr_148);
  if (item_ptr == 0)
  {
    item_ptr = ((void *) object_ptr) + 0x14c;
    GT_STORE_P(object_ptr->ptr_148 , (void *) item_ptr);
  }
  offset = item_ptr->u32_4;
  if (0x1f < offset)
  {
    sceKernelCpuResumeIntr(result);
    item_ptr = FUN_00331dac(object_ptr, 0x10c);
    if (item_ptr == 0)
    {
      return 0xffffffff;
    }
    result = sceKernelCpuSuspendIntr();
    word = object_ptr->u32_148;
    offset = 0;
    item_ptr->u32_4 = 0;
    item_ptr->u32_0 = word;
    item_ptr->u32_108 = 0;
    GT_STORE_P(object_ptr->ptr_148 , (void *) item_ptr);
  }
  ((u32 *) item_ptr)[offset + 2] = value;
  item_ptr->u32_4 = offset + 1;
  sceKernelCpuResumeIntr(result);
  return 0;
}
