/* GT PSP EBOOT 0x0037d5dc - leading-zero count of a 32-bit word */
#include "r7_audio.h"

s32 audio_clz_count_0037d5dc(u32 value)
{
    return (s32)r7au_clz32(value);
}
