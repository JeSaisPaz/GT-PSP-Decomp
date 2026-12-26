/* GT PSP EBOOT 0x00375f58 - leaf helper */
#include "p2r9s_b13_01.h"
u32 p2r9s_p2r9s_b13_01_00375f58(s32 value, Arg1Object_46e3bd *value2)
{
  u32 result;
  LocalView_p2r9s_b13_01_00375f58_ptr *object_ptr;
  void *aux_ptr;
  LocalView_p2r9s_b13_01_00375f58_tmp3 *item_ptr;
  LocalView_p2r9s_b13_01_00375f58_ptr2 *node_ptr;
  result = sceKernelCpuSuspendIntr_00476888();
  item_ptr = (LocalView_p2r9s_b13_01_00375f58_tmp3 *) ((__INTPTR_TYPE__) GenSrem(value, 0x20));
  value2->s32_37c = value;
  object_ptr = (void *) gen_arrs32_0056ed1c;
  do
  {
    if (((u32 *) object_ptr)[(__UINTPTR_TYPE__) (((void *) item_ptr) + 0x21)] == 0)
    {
      GT_STORE_P(((GT_PTR32(void) *) object_ptr)[(__UINTPTR_TYPE__) (((void *) item_ptr) + 1)], (void *) ((void *) value2));
      ((u32 *) object_ptr)[(__UINTPTR_TYPE__) (((void *) item_ptr) + 0x21)] = value;
      sceKernelCpuResumeIntr_004768a8(result);
      if (object_ptr != 0)
      {
        return 0;
      }
      label_1:
      aux_ptr = (void *) FUN_00331dac(GT_LOAD_P(void, gen_ptr_004dce60), 0x104);

      FUN_f1a2_00332018(aux_ptr, 0, 0x104);
      item_ptr = (LocalView_p2r9s_b13_01_00375f58_tmp3 *) (((u8 *) aux_ptr) + (((s32) ((__INTPTR_TYPE__) item_ptr)) * 4));
      GT_STORE_P(item_ptr->ptr_4 , (void *) value2);
      item_ptr->s32_84 = value;
      result = sceKernelCpuSuspendIntr_00476888();
      GT_STORE_P(node_ptr->ptr_0 , (void *) aux_ptr);
      sceKernelCpuResumeIntr_004768a8(result);
      return 0;
    }
    if (value == ((u32 *) object_ptr)[(__UINTPTR_TYPE__) (((void *) item_ptr) + 0x21)])
    {
      sceKernelCpuResumeIntr_004768a8(result);
      return 0xffffffff;
    }
    node_ptr = (void *) object_ptr;
    if (((void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00375f58_ptr, object_ptr->ptr_0)) == 0)
    {
      sceKernelCpuResumeIntr_004768a8(result);
      goto label_1;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00375f58_ptr, object_ptr->ptr_0);
  }
  while (1);
}
