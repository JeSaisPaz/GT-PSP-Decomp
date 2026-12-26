/* GT PSP EBOOT 0x003306bc - leaf helper */
#include "p2r8_b12_01.h"
void p2r8_p2r8_b12_01_003306bc(Arg0Object_0e6a6f *value)
{
  u32 *aux_ptr;
  u32 result;
  void *temp_ptr;
  LocalView_p2r8_b12_01_003306bc_ptr2 *object_ptr;
  result = sceKernelCpuSuspendIntr_00476888();
  object_ptr = GT_LOAD_P(void, value->voidptr_8);
  temp_ptr = GT_LOAD_P(void, value->voidptr_c);
  value->u32_8 = 0;
  value->u32_c = 0;
  if ((value->s32_20 != 0) && (object_ptr != 0))
  {
    if (GT_LOAD_P(LocalView_p2r8_b12_01_NestedView_003306bc_1, value->ptr_14) == 0)
    {
      GT_STORE_P(value->ptr_10 , object_ptr);
    }
    else
    {
      GT_STORE_P(GT_LOAD_P(LocalView_p2r8_b12_01_NestedView_003306bc_1, value->ptr_14)->ptr_0 , object_ptr);
    }
    GT_STORE_P(value->ptr_14 , temp_ptr);
    object_ptr = 0;
  }
  sceKernelCpuResumeIntr_004768a8(result);
  while (object_ptr != 0)
  {
    aux_ptr = ((void *) object_ptr) + 4;
    object_ptr = GT_LOAD_P(LocalView_p2r8_b12_01_003306bc_ptr2, object_ptr->ptr_0);
    sceKernelWakeupThread_00476990(*aux_ptr);
  }

  return;
}
