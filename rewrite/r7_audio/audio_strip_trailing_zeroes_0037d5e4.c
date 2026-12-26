/* GT PSP EBOOT 0x0037d5e4 - shift a word right past its trailing zeroes */
#include "r7_audio.h"

u32 audio_strip_trailing_zeroes_0037d5e4(u32 *inout)
{
    u32 value;
    u32 reversed;
    u32 rotated;
    u32 count;

    value = *inout;
    reversed = ((value >> 1) & 0x55555555u) | ((value & 0x55555555u) << 1);
    reversed = ((reversed >> 2) & 0x33333333u) | ((reversed & 0x33333333u) << 2);
    reversed = ((reversed >> 4) & 0x0f0f0f0fu) | ((reversed & 0x0f0f0f0fu) << 4);
    reversed = ((reversed >> 8) & 0x00ff00ffu) | ((reversed & 0x00ff00ffu) << 8);
    rotated = (reversed >> 16) | (reversed << 16);
    count = r7au_clz32(rotated);
    *inout = value >> (count & 0x1fu);
    return count;
}
