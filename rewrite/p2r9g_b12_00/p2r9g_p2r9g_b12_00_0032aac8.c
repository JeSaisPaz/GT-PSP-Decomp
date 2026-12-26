/* GT PSP EBOOT 0x0032aac8 - leaf helper */
#include "p2r9g_b12_00.h"
s32 p2r9g_p2r9g_b12_00_0032aac8(void)
{
  u32 result;
  FnPtr_0032aac8_ptr word;
  LocalView_p2r9g_b12_00_0032aac8_ptr2 *object_ptr;
  s32 *aux_ptr;
  void *temp_ptr;
  gen_data_005650f0 = sceKernelGetThreadId_004769e8();
  result = sceKernelSetAlarm_00476a48(0x1046a, (u32) ((__INTPTR_TYPE__) FUN_0032a964), 0);
  while (gen_u8_005650f4 != '\0')
  {
    FUN_00330888(gen_arru8_005650c4);
    if (GT_LOAD_P(void, gen_ptr_005650c0) == 0)
    {
      FUN_00330b2c(gen_arru8_005650c4);
    }
    FUN_00330b24(gen_arru32_005650c4);
    FUN_00330888(gen_arru8_005650c4);
    object_ptr = GT_LOAD_P(void, gen_ptr_005650c0);
    GT_STORE_P(gen_ptr_005650c0 , 0);
    FUN_00330b24(gen_arru32_005650c4);
    if (object_ptr != 0)
    {
      while (1)
      {
        aux_ptr = (s32 *) GT_LOAD_P(Vtable_0032aac8_ptr2, object_ptr->ptr_0);
        temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_30);
        if (temp_ptr != 0)
        {
          ((u32 (*)(u32)) ((__INTPTR_TYPE__) temp_ptr))(object_ptr->s32_34);
        }
        FUN_00324c74(((void *) object_ptr) + 4);
        if (aux_ptr == 0)
          break;
        object_ptr = (void *) aux_ptr;
      }

    }
    sceKernelCheckCallback_004769f0();
  }

  return sceKernelCancelAlarm_00476a60(result);
}
