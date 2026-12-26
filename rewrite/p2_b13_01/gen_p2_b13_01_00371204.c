/* GT PSP EBOOT 0x00371204 - leaf helper */
#include "p2_b13_01.h"
void gen_p2_b13_01_00371204(Arg0Object_dc184e *value, Arg1Object_ad7800 *value2)
{
  u32 word;
  s32 index;
  u32 *aux_ptr;
  FUN_0037050c(value, value2);
  index = value2->s32_9bc;
  if ((0x132 < index) || ((aux_ptr = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((void *) value) + (index * 4)))), gen_arru8_0056ebb4[index] != '\x04')))
  {
    FUN_00373b04();
  }
  word = (*aux_ptr) & 0xfffffffe;
  value->u32_4d0 = word;
  *aux_ptr = word;
  return;
}
