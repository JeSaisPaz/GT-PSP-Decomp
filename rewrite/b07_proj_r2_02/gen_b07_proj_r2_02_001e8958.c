/* GT PSP EBOOT 0x001e8958 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001e8958(Arg0Object_88bb85 *value, s32 value2)
{
  Frame_001e8958 frame;
  s32 *aux_ptr;
  s32 offset;
  if (value2 == 10)
  {
    value->s32_c = value->s32_c + (-1);
  }
  aux_ptr = GT_LOAD_P(void, value->voidptr_18);
  if (aux_ptr == GT_LOAD_P(void, value->voidptr_1c))
  {
    frame.slot_20[0] = value2;
    fn_str_vector_m_insert_aux_004068a0(((void *) value) + 0x14, aux_ptr, frame.slot_20);
  }
  else
  {
    offset = 0;
    if (aux_ptr != 0)
    {
      *aux_ptr = value2;
      offset = value->s32_18;
    }
    value->s32_18 = offset + 4;
  }
  return;
}
