/* GT PSP EBOOT 0x002a59dc - leaf helper */
#include "p3_alclean_04.h"
void p3al_p3_alclean_04_002a59dc(Arg0Object_61834e *value, void *value2)
{
  Frame_002a59dc frame;
  u32 result;
  void *aux_ptr;
  if (value->u32_44 < 0xe)
  {
    aux_ptr = GT_LOAD_P(void, value->voidptr_4);
    if (aux_ptr == 0)
    {
      FUN_00257b7c(gen_str_004af0b0);
    }
    thunk_FUN_0029df40(aux_ptr, value2);
  }
  else
  {
    aux_ptr = GT_LOAD_P(void, value->voidptr_4);
    if (aux_ptr == 0)
    {
      FUN_00257b7c(gen_str_004af0b0);
    }
    result = FUN_0026dc1c(aux_ptr);
    FUN_002a55e8(frame.slot_2c, value, result);
    FUN_b3b3_003815e0(value2, frame.slot_2c);
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_2c[0]), gen_arru8_00570fd0))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc), frame.slot_30);
    }
  }
  return;
}
