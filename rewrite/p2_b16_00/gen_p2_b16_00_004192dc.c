/* GT PSP EBOOT 0x004192dc - leaf helper */
#include "p2_b16_00.h"
void *gen_p2_b16_00_004192dc(Arg0Object_5c4f79 *value, s32 value2, Arg2Object_9d3597 *value3, u32 *object4)
{
  void *aux_ptr;
  u32 result;
  if ((value2 != 0) || ((result = 1, (((void *) value3) != (((void *) value) + 4)) && ((result = 0, (*object4) < value3->u32_10)))))
  {
    result = 1;
  }
  aux_ptr = FUN_00257c20(0x18, 4);
  if (((void *) (((u8 *) aux_ptr) + 0x10)) != 0)
  {
    FUN_b3b3_0026572c((void *) (((u8 *) aux_ptr) + 0x10), object4);
    thunk_FUN_03b0_00257a78((void *) (((u8 *) aux_ptr) + 0x14), (u32 *) (((u8 *) object4) + 4));
  }
  FUN_7c5b_0035b2b8(result, aux_ptr, value3, ((void *) value) + 4);
  value->s32_14 = value->s32_14 + 1;
  return aux_ptr;
}
