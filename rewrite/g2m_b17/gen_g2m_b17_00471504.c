/* GT PSP EBOOT 0x00471504 - leaf helper */
#include "g2m_b17.h"
void *gen_g2m_b17_00471504(void *object1, u32 value2, u32 value3)
{
  u32 text = *((u32 *) gt_ptr_from_u32(value3));
  return fn_str_basic_string_insert_004712bc(object1, value2, gt_ptr_from_u32(text), *((u32 *) gt_ptr_from_u32(text - 0xc)));
}
