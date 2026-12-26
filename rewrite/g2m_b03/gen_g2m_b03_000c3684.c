/* GT PSP EBOOT 0x000c3684 - leaf helper */
#include "g2m_b03.h"
extern u8 gen_data_004d91b8[];
s32 gen_g2m_b03_000c3684(Arg0Object_f0f434 *object, u32 value2)
{
  s8 word;
  s32 state;
  s32 status;
  s8 *aux_ptr;
  s32 offset;
  if (9 < value2)
  {
    value2 = 6;
  }
  offset = 0;
  aux_ptr = (s8 *) ((__INTPTR_TYPE__) ((value2 * 8) + gt_u32_from_ptr(gen_data_004d91b8)));
  word = *aux_ptr;
  while (1)
  {
    status = (s32) word;
    offset = offset + 1;
    aux_ptr = (void *) (((u8 *) aux_ptr) + 1);
    if (status == (-1))
    {
      return -1;
    }
    state = GT_LOAD_FN(Vcall_000c3684_1, GT_LOAD_P(Vtable_000c3684_object, object->ptr_0)->ptr_18)(object, status);
    if (state != 0)
      break;
    if (offset == 8)
    {
      return -1;
    }
    word = *aux_ptr;
  }

  return status;
}
