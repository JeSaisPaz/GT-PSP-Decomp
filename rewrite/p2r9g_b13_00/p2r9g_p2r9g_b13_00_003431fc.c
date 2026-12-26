/* GT PSP EBOOT 0x003431fc - leaf helper */
#include "p2r9g_b13_00.h"
void p2r9g_p2r9g_b13_00_003431fc(Arg0Object_79a216 *object, u32 *object2, s8 value3)
{
  Frame_003431fc frame;
  u32 result;
  s32 state;
  u32 call_result;
  FUN_0033ba98(frame.slot_38);
  call_result = *object2;
  frame.slot_3c = 0x2400;
  result = FUN_0033b8a0(frame.slot_38);
  state = sceNetAdhocPdpRecv_00476e50(call_result, result, frame.slot_40, ((u8 *) object) + 0x8d, &frame.slot_3c, 0, 1);
  if (((-1) < state) && (value3 == '\0'))
  {
    GT_LOAD_FN(Vcall_003431fc_1, GT_LOAD_P(Vtable_003431fc_object, object->ptr_0)->ptr_b0)(object, frame.slot_38, ((s32) ((__INTPTR_TYPE__) object)) + 0x8d, frame.slot_3c);
  }
  return;
}
