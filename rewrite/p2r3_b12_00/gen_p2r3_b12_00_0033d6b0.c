/* GT PSP EBOOT 0x0033d6b0 - leaf helper */
#include "p2r3_b12_00.h"
void gen_p2r3_b12_00_0033d6b0(Arg0Object_f9f739 *value, u32 value2, u32 value3, Arg3Object_909300 *value4, s32 value5)
{
  s8 *aux_ptr;
  LocalView_p2r3_b12_00_0033d6b0_ptr2 *object_ptr;
  void *temp_ptr;
  LocalView_p2r3_b12_00_0033d6b0_tmp2 *item_ptr;
  LocalView_p2r3_b12_00_0033d6b0_tmp3 *node_ptr;
  s32 offset;
  (void) value2;
  (void) value3;
  item_ptr = ((void *) value) + 0x454;
  if (value5 == 0xc)
  {
    if (value->s32_8d4 != 0)
    {
      offset = 0;
      temp_ptr = item_ptr;
      node_ptr = (void *) item_ptr;
      while (aux_ptr = (void *) (((u8 *) temp_ptr) + 0x400), temp_ptr = ((u8 *) temp_ptr) + 1, ((*aux_ptr) == '\0') || (((s32) value4->s16_8) != node_ptr->s32_200))
      {
        offset = offset + 1;
        node_ptr = ((void *) node_ptr) + 4;
        if (value->s32_8d4 == offset)
        {
          return;
        }
      }

      if ((-1) < offset)
      {
        object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((void *) item_ptr) + (offset * 4)))));
        if ((object_ptr != 0) && ((item_ptr = GT_LOAD_P(LocalView_p2r3_b12_00_0033d6b0_tmp2, object_ptr->ptr_0), item_ptr != 0)))
        {
          item_ptr->u16_16 = value4->u16_a;
        }
        return;
      }
    }
  }
  return;
}
