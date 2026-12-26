/* GT PSP EBOOT 0x0033d5e4 - leaf helper */
#include "p2r3_b12_00.h"
u32 gen_p2r3_b12_00_0033d5e4(Arg0Object_f9f739 *value, s32 value2)
{
  s8 *aux_ptr;
  LocalView_p2r3_b12_00_0033d5e4_ptr2 *object_ptr;
  void *temp_ptr;
  LocalView_p2r3_b12_00_0033d5e4_tmp2 *item_ptr;
  s32 offset;
  LocalView_p2r3_b12_00_0033d5e4_tmp4 *node_ptr;
  u32 word;
  void *call_ptr;
  call_ptr = ((void *) value) + 0x12c;
  node_ptr = ((void *) value) + 0x454;
  FUN_003304e0(call_ptr);
  if (value->s32_8d4 != 0)
  {
    offset = 0;
    temp_ptr = node_ptr;
    item_ptr = (void *) node_ptr;
    do
    {
      aux_ptr = (void *) (((u8 *) temp_ptr) + 0x400);
      temp_ptr = ((u8 *) temp_ptr) + 1;
      if (((*aux_ptr) != '\0') && (value2 == item_ptr->s32_200))
      {
        if (((-1) < offset) && ((object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((void *) node_ptr) + (offset * 4))))), (object_ptr != 0) && ((node_ptr = GT_LOAD_P(LocalView_p2r3_b12_00_0033d5e4_tmp4, object_ptr->ptr_0), node_ptr != 0)))))
        {
          word = node_ptr->u32_4;
          FUN_0033057c(call_ptr);
          return word;
        }
        break;
      }
      offset = offset + 1;
      item_ptr = ((void *) item_ptr) + 4;
    }
    while (value->s32_8d4 != offset);
  }
  FUN_0033057c(call_ptr);
  return 0;
}
