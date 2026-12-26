/* GT PSP EBOOT 0x002106ec - leaf helper */
#include "p2r2_b08_00.h"
u32 fn_str_mmenugameobjectmanager_002106ec(u32 value1, void *object2)
{
  (void) value1;
  Frame_002106ec frame;
  FUN_1eba_00210610(frame.slot_20, object2);
  if (frame.slot_20[0] == 0)
  {
    FUN_00257b7c(gen_str_004a5a6c);
  }
  fn_str_mmanager_ae06_00210418(frame.slot_20[0]);
  return FUN_4202_002579ec(frame.slot_20);
}
