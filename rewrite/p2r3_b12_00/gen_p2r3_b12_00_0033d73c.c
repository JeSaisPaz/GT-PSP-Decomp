/* GT PSP EBOOT 0x0033d73c - leaf helper */
#include "p2r3_b12_00.h"
void gen_p2r3_b12_00_0033d73c(Arg0Object_f9f739 *value, s32 value2, u32 value3, Arg3Object_9f0257 *value4, s32 value5, u32 value6, u32 value7, u32 value8)
{
  Frame_0033d73c frame;
  s8 *aux_ptr;
  u16 word;
  LocalView_p2r3_b12_00_0033d73c_ptr2 *object_ptr;
  void *temp_ptr;
  LocalView_p2r3_b12_00_0033d73c_tmp2 *item_ptr;
  LocalView_p2r3_b12_00_0033d73c_tmp3 *node_ptr;
  void *call_ptr;
  (void) value3;
  (void) value6;
  if (value5 == 0xc)
  {
    node_ptr = ((void *) value) + 0x454;
    word = ((s16) value4->u16_8);
    frame.slot_20 = 0;
    frame.slot_1c = 0;
    frame.slot_18 = (((u32) ((u16) 1)) << 16) | ((u16) word);
    if (value->s32_8d4 != 0)
    {
      value2 = 0;
      temp_ptr = node_ptr;
      item_ptr = (void *) node_ptr;
      do
      {
        aux_ptr = (void *) (((u8 *) temp_ptr) + 0x400);
        temp_ptr = ((u8 *) temp_ptr) + 1;
        if (((*aux_ptr) != '\0') && (((s32) ((s16) word)) == item_ptr->s32_200))
        {
          if (((-1) < value2) && (((object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((void *) node_ptr) + (value2 * 4))))), (object_ptr != 0) && ((node_ptr = GT_LOAD_P(LocalView_p2r3_b12_00_0033d73c_tmp3, object_ptr->ptr_0), node_ptr != 0)))) && (node_ptr->s16_16 != 0)))
          {
            frame.slot_18 = (u32) word;
          }
          break;
        }
        value2 = value2 + 1;
        item_ptr = ((void *) item_ptr) + 4;
      }
      while (value->s32_8d4 != value2);
    }
    call_ptr = FUN_0033b098(((void *) value) + 0x8dc, value2, value7, value8);
    if (call_ptr != 0)
    {
      FUN_0033c950(value, call_ptr, 0x2715, &frame.slot_20, 0xc, 1);
    }
  }
  return;
}
