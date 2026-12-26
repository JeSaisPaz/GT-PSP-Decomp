/* GT PSP EBOOT 0x001b9d18 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001b9d18(Arg0Object_65993c *value, s32 *object2, s32 *object3)
{
  Frame_001b9d18 frame;
  LocalView_p2_b06_01_001b9d18_ptr *object_ptr;
  if ((*object3) == gen_data_004f2f10)
  {
    frame.slot_30 = FUN_001b6b0c(value);
    thunk_FUN_32e0_00257ab8(frame.slot_2c, &frame.slot_30);
    FUN_00277544(frame.slot_28, object3, frame.slot_2c);
    if (object2 != frame.slot_28)
    {
      FUN_f599_00257ad8(object2, frame.slot_28[0]);
    }
    FUN_4202_002579ec(frame.slot_28);
    FUN_002579ec(frame.slot_2c);
  }
  else
    if ((((value->s32_5c == 0) || ((fn_str_mmanager_1515_001b98ec(value, object2, object3), (*object2) == 0))) && ((thunk_FUN_002795fc(value, object2, object3), (*object2) == 0))) && ((object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b9d18_ptr, value->ptr_3c), (object_ptr != 0) && (object_ptr->s32_4 != 0))))
  {
    GT_LOAD_FN(Vcall_001b9d18_1, GT_LOAD_P(Vtable_001b9d18_ptr, object_ptr->ptr_0)->ptr_10c)(object_ptr, object2, object3);
    FUN_00277ebc(value, object3, object2);
  }
  return;
}
