/* GT PSP EBOOT 0x003afae4 - leaf helper */
#include "p2r9g_b14_01.h"
s32 p2r9g_p2r9g_b14_01_003afae4(Arg0Object_311d3c *object, u32 *object2, u32 *object3)
{
  s32 word;
  u32 *aux_ptr;
  s32 offset;
  s32 delta;
  delta = object->s32_0;
  aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  word = ((s32) ((__INTPTR_TYPE__) object2)) - delta;
  if ((aux_ptr == GT_LOAD_P(void, object->voidptr_8)) || (aux_ptr != object2))
  {
    fn_str_vector_m_insert_aux_2164_003af5fc(object, object2, object3);
    delta = object->s32_0;
  }
  else
  {
    offset = 0;
    if (aux_ptr != 0)
    {
      *aux_ptr = *object3;
      offset = object->s32_4;
      delta = object->s32_0;
    }
    object->s32_4 = offset + 4;
  }
  return delta + ((word >> 2) * 4);
}
