/* GT PSP EBOOT 0x000a7b20 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000a7b20_op(GenObj_rem_arg0_040fea *object)
{
  u8 word;
  s32 offset;
  GT_STORE_P(object->f_0 , gen_tbl_004beed8);
  offset = 7;
  do
  {
    word = offset != 0;
    offset = offset + (-1);
  }
  while (word);
  offset = 6;
  do
  {
    word = offset != (-1);
    offset = offset + (-1);
  }
  while (word);
  object->f_3c4 = GenBitsF32(0x3f800000u);
  object->f_3c8 = GenBitsF32(0x40000000u);
  object->f_3cc = 0;
  object->f_3d4 = 0;
  object->f_3d8 = 0;
  object->f_3dc = 0;
  object->f_3e8 = 0;
  object->f_3ec = 0;
  object->f_3f8 = 0;
  object->f_3fc = 0;
  object->f_418 = 0;
  object->f_438 = 0;
  object->f_439 = 0;
  object->f_43a = 0;
  object->f_43b = 0;
  object->f_43c = 0;
  object->f_43d = 0;
  object->f_43f = 0;
  gen_callee_00332018(((void *) object) + 4, 0xbd, 0x48);
  gen_callee_00332018(((void *) object) + 0x4c, 0xbd, 0x48);
  return;
}
