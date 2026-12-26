/* GT PSP EBOOT 0x0009ebf8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009ebf8(GenObj_front_08_arg0_08a71e *object, s32 value2)
{
  s32 *handle;
  void *handle2;
  u8 *handle3;
  s32 *handle4;
  s32 offset;
  void *handle5;
  GT_STORE_P(object->f_0 , gen_tbl_004be7e8);
  handle = gen_callee_7e7948_0036061c((value2 * 0x7c) + 4);
  *handle = value2;
  if (value2 != 0)
  {
    offset = 0;
    handle4 = ((void *) handle) + 4;
    do
    {
      offset = offset + 1;
      gen_callee_87a56a_0009cf44(handle4);
      handle4 = ((void *) handle4) + 124;
    }
    while (value2 != offset);
  }
  GT_STORE_P(object->f_4_ptr2 , ((void *) handle) + 4);
  handle2 = gen_callee_0c0786_0035e344(0x40);
  gen_callee_777ad5_0009d0b4(handle2, value2, GT_LOAD_P(u8, object->f_4));
  GT_STORE_P(object->f_8_ptr1 , handle2);
  handle5 = gen_callee_7e7948_0036061c(value2);
  GT_STORE_P(object->f_c_ptr1 , handle5);
  if (0 < value2)
  {
    offset = 0;
    do
    {
      handle3 = ((void *) GT_LOAD_P(void, object->f_c)) + offset;
      offset = offset + 1;
      *handle3 = 0xff;
    }
    while (value2 != offset);
  }
  return;
}
