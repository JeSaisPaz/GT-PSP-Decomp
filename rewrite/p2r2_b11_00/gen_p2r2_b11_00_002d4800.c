/* GT PSP EBOOT 0x002d4800 - leaf helper */
#include "p2r2_b11_00.h"
void *gen_p2r2_b11_00_002d4800(s8 *object, void *value2, void *value3)
{
  Frame_002d4800 frame;
  void *aux_ptr;
  s32 state;
  if (object == 0)
  {
    aux_ptr = 0;
  }
  else
  {
    do
    {
      object = FUN_002d4754(object, frame.slot_820);
      if (((*object) == '\0') && (frame.slot_820[0] == '\0'))
      {
        return 0;
      }
      aux_ptr = FUN_002d45f0(frame.slot_820, frame.slot_420, gen_arru8_0048c8a4, gen_arru8_0048c8a8);
      state = FUN_aae9_00331fd8(frame.slot_420, value2);
    }
    while (state != 0);
    FUN_3978_00377b6c(value3, aux_ptr);
    aux_ptr = (void *) 1;
  }
  return aux_ptr;
}
