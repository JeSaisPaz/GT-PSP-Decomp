/* GT PSP EBOOT 0x0008e544 - leaf helper */
#include "gen_sg2_chunk4.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void gen_sg2_chunk4_0008e544(GenObj_sg2_chunk4_arg0_e46c31 *object)
{
  s32 offset;
  u32 result;
  u32 result2;
  u32 result3;
  offset = gen_callee_4a7a3c_0008e474(object);
  if (((offset == 0) && ((offset = gen_callee_365ac7_0008d290(object), offset != 0))) && (((u32 *) object)[object->f_74 + 0x14] != 0x481907ff))
  {
    gen_callee_8a94c3_0008d44c(object);
    result = gen_callee_1ef8bc_000944d4(object->f_c, object->f_1c);
    offset = object->f_74;
    object->f_28 = result;
    gen_callee_c03a72_0008c288(gt_ptr_from_u32(((u32 *) object)[offset + 0x11]), ((u32 *) object)[offset + 0xb], ((u32 *) object)[offset + 0xe]);
    result3 = object->f_28;
    result = gen_callee_387c00_0008cc5c(((u32 *) object)[object->f_74 + 0x11], 0);
    result2 = gen_callee_e7d247_0008cb20(((u32 *) object)[object->f_74 + 0x11], 0);
    gen_callee_d55263_00092070(result3, result, result2);
    result2 = object->f_0;
    result = gen_callee_f8b7b6_0008b548(((u32 *) object)[object->f_74 + 0x11]);
    gen_callee_bcb5eb_0008e468(result2, result, 0, object->f_1c, object->f_4, object->f_c);
    gen_callee_9f0610_000923c4(object->f_28);
    return;
  }
  return;
}
