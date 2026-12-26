/* GT PSP EBOOT 0x002f62bc - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002f62bc(Arg0Object_315c50 *value, u32 value2, u8 value3, u32 value4, u32 value5)
{
  void *aux_ptr;
  u32 result;
  LocalView_p2r9g_b11_00_002f62bc_tmp3 *object_ptr;
  u64 call_result;
  if (value->s32_34 != 0)
  {
    call_result = FUN_002f5df0(value, value4);
    aux_ptr = (void *) ((__INTPTR_TYPE__) ((s32) (((u64) call_result) >> 0x20)));
    object_ptr = (LocalView_p2r9g_b11_00_002f62bc_tmp3 *) ((__INTPTR_TYPE__) ((s32) call_result));
    if (object_ptr != aux_ptr)
    {
      result = object_ptr->u32_4;
      while (1)
      {
        FUN_002f6208(value, value2, value3, result, value5);
        if ((((void *) object_ptr) + 8) == aux_ptr)
          break;
        result = object_ptr->u32_c;
        object_ptr = ((void *) object_ptr) + 8;
      }

    }
  }
  return;
}
