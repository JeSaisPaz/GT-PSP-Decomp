/* GT PSP EBOOT 0x00372940 - leaf helper */
#include "p2r8_b13_01.h"
void *p2r8_p2r8_b13_01_00372940(s32 *object)
{
  u32 result;
  s32 *aux_ptr;
  u32 *temp_ptr;
  LocalView_p2r8_b13_01_00372940_tmp2 *object_ptr;
  if ((object == 0) || ((*object) == 0))
  {
    return 0;
  }
  result = sceKernelCpuSuspendIntr_00476888();
  gen_data_0056ecec = result;
  if (GT_LOAD_P(void, gen_ptr_0056ecf8) != 0)
  {
    aux_ptr = GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) GT_LOAD_P(void, gen_ptr_0056ecf8)) + 0xc)));
    temp_ptr = (void *) gen_arru32_0056ecf8;
    object_ptr = GT_LOAD_P(void, gen_ptr_0056ecf8);
    while (1)
    {
      if (object == aux_ptr)
      {
        *temp_ptr = object_ptr->u32_14;
        sceKernelCpuResumeIntr_004768a8(result);
        return object_ptr;
      }
      temp_ptr = &object_ptr->u32_14;
      object_ptr = GT_LOAD_P(void, object_ptr->voidptr_14);
      if (object_ptr == 0)
        break;
      aux_ptr = (void *) GT_LOAD_P(LocalView_p2r8_b13_01_NestedView_00372940_1, object_ptr->ptr_c);
    }

  }
  temp_ptr = (void *) gen_arru32_0056ecf4;
  object_ptr = GT_LOAD_P(void, gen_ptr_0056ecf4);
  do
  {
    if (object_ptr == 0)
    {
      sceKernelCpuResumeIntr_004768a8(result);
      FUN_00373b04();
    }
    if ((object_ptr->u32_10 & 1) == 0)
    {
      if (((void *) object) == GT_LOAD_P(LocalView_p2r8_b13_01_NestedView_00372940_1, object_ptr->ptr_c))
      {
        *temp_ptr = object_ptr->u32_14;
        sceKernelCpuResumeIntr_004768a8(result);
        return object_ptr;
      }
    }
    else
      if (object == GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b13_01_NestedView_00372940_1, object_ptr->ptr_c)->voidptr_0))
    {
      *temp_ptr = object_ptr->u32_14;
      FUN_1eba_00331254(GT_LOAD_P(LocalView_p2r8_b13_01_NestedView_00372940_1, object_ptr->ptr_c));
      sceKernelCpuResumeIntr_004768a8(gen_data_0056ecec);
      return object_ptr;
    }
    temp_ptr = &object_ptr->u32_14;
    object_ptr = GT_LOAD_P(void, object_ptr->voidptr_14);
  }
  while (1);
}
