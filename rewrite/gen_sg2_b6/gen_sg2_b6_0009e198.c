/* GT PSP EBOOT 0x0009e198 - leaf helper */
#include "gen_sg2_b6.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void gen_sg2_b6_0009e198(GenObj_sg2_b6_arg0_3cb8c8 *object, s32 value2, u32 value3)
{
  s32 offset;
  s32 offset2;
  gen_callee_82a81b_003043e4(object);
  GT_STORE_P(object->f_0 , gen_tbl_004be7d0);
  object->f_3c = value3;
  object->f_38 = value2;
  if (0 < value2)
  {
    offset2 = 0;
    offset = 0;
    do
    {
      offset2 = offset2 + 1;
      GT_STORE_P(*((GT_PTR32(u32) *) ((void *) (((u8 *) ((void *) (((u8 *) GT_LOAD_P(void, object->f_3c_ptr)) + offset))) + 4))), (void *) object);
      offset = offset + 0x7c;
    }
    while (value2 != offset2);
  }
  return;
}
