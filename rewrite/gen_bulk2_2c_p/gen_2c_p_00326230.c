/* GT PSP EBOOT 0x00326230 - leaf helper */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_00326230(float fvalue1, float fvalue2, float fvalue3)
{
  GenFrame_00326230 frame;
  gen_callee_003260ec(&frame.f_20, &frame.f_1c, frame.f_18, fvalue1, fvalue2, fvalue3);
  return (((((s32) (frame.f_20 * 255.0f)) & 0xffU) | ((((s32) (frame.f_1c * 255.0f)) & 0xffU) << 8)) | ((((s32) (frame.f_18[0] * 255.0f)) & 0xffU) << 0x10)) | 0xff000000;
}
