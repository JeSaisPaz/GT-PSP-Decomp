/* GT PSP EBOOT 0x0036dec8 - unpack double bits and convert the rounded mantissa to single precision */
#include "gen_bulk2_33_h.h"

typedef struct __attribute__((aligned(16))) {
    u32 input_low;
    u32 input_high;
    u32 double_class;
    u32 double_sign;
    u32 double_exponent;
    u32 reserved_word;
    u32 mantissa_low;
    s32 mantissa_high;
} DecodeFrame_0036dec8;

float gen_33_h_0036dec8(u32 input_low, u32 input_high)
{
  DecodeFrame_0036dec8 frame;
  frame.input_low = input_low;
  frame.input_high = input_high;
  gen_callee2_0036e314(&frame.input_low, &frame.double_class);
  return gen_callee_0036e004(frame.double_class, frame.double_sign, frame.double_exponent,
                     (((u32)((frame.mantissa_low & 0x3fffffff) != 0)) | (frame.mantissa_high << 2)) | (frame.mantissa_low >> 0x1e));
}
