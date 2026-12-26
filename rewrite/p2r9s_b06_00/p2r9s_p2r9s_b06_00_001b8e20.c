/* GT PSP EBOOT 0x001b8e20 - leaf helper */
#include "p2r9s_b06_00.h"
Arg0Object_016b34 *p2r9s_p2r9s_b06_00_001b8e20(Arg0Object_016b34 *object, Arg1Object_86066b *value2, s32 value3, void *value4)
{
  Frame_001b8e20 frame;
  s32 state;
  void *aux_ptr;
  u32 result;
  GT_STORE_P(object->ptr_0 , (void *) gen_arru8_00570fdc);
  state = value2->s32_4c;
  if (state != 0)
  {
    if (value3 != state)
    {
      p2r9s_p2r9s_b06_00_001b8e20((void *) (&frame.slot_2c), (void *) ((__INTPTR_TYPE__) state), value3, value4);
      FUN_00384f44(frame.slot_28, &frame.slot_2c);
      aux_ptr = (void *) FUN_00331f60(value4);
      fn_str_basic_string_append_003ead1c(frame.slot_28, value4, aux_ptr);
      FUN_003815e0(object, frame.slot_28);
      if ((GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc)) != gen_arru8_00570fd0)
      {
        state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_28[0]) + (-4), 0xffffffff);
        if (state < 1)
        {
          FUN_0038142c(GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc), frame.slot_2f);
        }
      }
      if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_2c), gen_arru8_00570fd0))
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), &frame.slot_30);
      }
    }
  }
  aux_ptr = (void *) FUN_00277db0(value2);
  result = FUN_9c7e_00331f60(aux_ptr);
  fn_str_basic_string_append_9346_003ead1c(object, aux_ptr, result);
  return object;
}
