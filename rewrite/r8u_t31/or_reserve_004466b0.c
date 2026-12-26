/* GT PSP EBOOT 0x004466b0 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void or_reserve_004466b0(GenObj_t31_arg0_29c835 *object, u32 value2)
{
  GenFrame_004466b0 frame;
  GenObj_t31_arg0_29c835 *entry;
  void *handle;
  void *handle2;
  void *handle3;
  s32 offset;
  entry = object;
  if (0x1111111 < value2)
  {
    entry = (void *) gen_str_004b0aec;
    gen_callee5_00356ddc(gt_u32_from_ptr(gen_str_004b0aec));
  }
  handle = GT_LOAD_P(void, entry->f_0);
  handle3 = 0;
  if (((u32) (((s32) ((u32) (((s32) ((u32) entry->f_8 - R8U_A(handle))) >> 4) * 0xeeeeeeefu)))) < value2)
  {
    handle2 = GT_LOAD_P(u8, entry->f_4);
    offset = 0;
    if (value2 != 0)
    {
      offset = value2 * 0xf0;
      handle3 = gen_callee2_00331da0(offset);
    }
    gen_callee_00445f74(handle, handle2, handle3, &frame.f_30);
    gen_callee_00445f64(GT_LOAD_P(void, object->f_0), GT_LOAD_P(u8, object->f_4), frame.f_2f);
    if (GT_LOAD_P(void, object->f_0) != 0)
    {
      gen_callee_00331254(*((u32 *) (((void *) object) + 0x0)));
    }
    object->f_8 = R8U_P(R8U_A((void *) handle3) + offset);
    GT_STORE_P(object->f_4 , R8U_P(R8U_A((void *) handle3) + ((((s32) (((void *) handle2) - ((void *) handle))) >> 4) * 0x10)));
    GT_STORE_P(object->f_0 , handle3);
  }
  return;
}
