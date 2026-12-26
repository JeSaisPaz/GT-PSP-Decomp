/* GT PSP EBOOT 0x00342d9c - leaf helper */
#include "p2r4_b13_00.h"
s32 gen_p2r4_b13_00_00342d9c(Arg0Object_481e74 *object, u32 value2, u8 value3)
{
  Frame_00342d9c frame;
  u16 result;
  u32 call_result;
  s32 state;
  LocalView_p2r4_b13_00_00342d9c_ptr *object_ptr;
  s32 status;
  (void) value2;
  status = -1;
  if (((s8) object->u8_8c) != '\0')
  {
    thunk_FUN_0033b7cc(frame.slot_40, gt_ptr_from_u32(value2));
    call_result = FUN_0033b8a0(frame.slot_40);
    result = FUN_0033ba54(frame.slot_40);
    state = sceNetAdhocPtpOpen_00476e28(((void *) object) + 0x70, 0, call_result, result, 0x2000, 500000, 0x1e, 0);
    status = -1;
    if ((-1) < state)
    {
      status = sceNetAdhocPtpConnect_00476e68(state, 0, value3);
      if (status == (-0x7fbef8f7))
      {
        status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00342d9c_object, object->ptr_0);
      }
      else
      {
        if (status < 0)
        {
          sceNetAdhocPtpClose_00476e00(state, 0);
          return -1;
        }
        status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00342d9c_object, object->ptr_0);
      }
      object_ptr = (void *) GT_LOAD_FN(Vcall_00342d9c_1, GT_LOAD_P(Vtable_00342d9c_object, object->ptr_0)->ptr_a0)(object, 0x2400);
      object_ptr->s32_0 = state;
      FUN_0033b8c0(((void *) object_ptr) + 4, ((void *) object) + 0x70);
      FUN_650c_0033b7cc(((u8 *) object_ptr) + 0x1a, frame.slot_40);
      object_ptr->u8_30 = 1;
      FUN_00342904(object, object_ptr);
      status = (s32) (__UINTPTR_TYPE__) object_ptr->s32_0;
    }
  }
  return status;
}
