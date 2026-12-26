/* GT PSP EBOOT 0x00343588 - leaf helper */
#include "p2r4_b13_00.h"
void gen_p2r4_b13_00_00343588(Arg0Object_d422a3 *object)
{
  u8 *object_bytes = (u8 *) object;
  u32 *aux_ptr;
  s32 offset;
  u64 result;
  offset = 7;
  FUN_003445c8(object);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d6ab8);
  thunk_FUN_003304b0(((void *) object) + 0x48);
  FUN_5ca4_0033ba98(object_bytes + 0x76);
  object->u8_8c = 0;
  result = sceKernelGetSystemTimeWide_0032a05c();
  aux_ptr = ((void *) object) + 0x489c;
  object->u64_4890 = result;
  object->u32_4898 = 0xffffffff;
  do
  {
    offset = offset + (-1);
    FUN_0033ba98(aux_ptr);
    aux_ptr = (u32 *) (((u8 *) aux_ptr) + 0x16);
  }
  while (offset != (-1));
  FUN_0031bda4(((void *) object) + 0x2c);
  object->u8_70 = 0;
  object->u8_75 = 0;
  object->u8_71 = 0;
  object->u8_72 = 0;
  object->u8_73 = 0;
  object->u8_74 = 0;
  FUN_deaa_00332018(object_bytes + 0x8d, 0, 0x4800);
  return;
}
