/* GT PSP EBOOT 0x000e6fa8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000e6fa8_op(GenObj_rem_arg0_bcfc30 *object, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  void *handle;
  void *handle2;
  s32 offset;
  void *handle3;
  gen_callee_000ea6c0((void *) object);
  GT_STORE_P(object->f_0 , gen_tbl_004bf8b8);
  object->f_58c = 0xffffffff;
  object->f_594 = 100;
  object->f_558 = 0xffffffff;
  object->f_55c = 0xffffffff;
  object->f_560 = 0;
  object->f_564 = 0;
  object->f_568 = 0;
  object->f_56c = 0;
  object->f_570 = 0;
  object->f_574 = 0;
  object->f_578 = 0xffffffff;
  object->f_57c = 0xffffffff;
  object->f_580 = 0xffffffff;
  object->f_584 = 0xffffffff;
  object->f_588 = 0;
  object->f_590 = 0;
  object->f_5b8 = 0;
  object->f_5b9 = 0;
  handle = gen_callee_0030579c();
  if (value2 != '\0')
  {
    handle2 = gen_callee_00306458(handle, 4);
    GT_STORE_P(object->f_538_ptr1 , handle2);
  }
  handle3 = gen_callee_0030580c(handle);
  GT_STORE_P(object->f_a8_ptr1 , handle3);
  offset = 0;
  do
  {
    offset = offset + 1;
    object->f_598 = 0xffffffff;
    object->f_5a8 = 0;
    object = ((void *) object) + 4;
  }
  while (offset != 4);
  return;
}
