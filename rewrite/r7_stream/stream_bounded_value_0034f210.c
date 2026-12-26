/* GT PSP EBOOT 0x0034f210 - compute a bounded value with one of two increments */
#include "r7_stream.h"

s32 stream_bounded_value_0034f210(u32 current, s32 add_a, s32 add_c, u32 bound_b, u32 bound_d)
{
    s32 result;

    result = 0;
    if (current != 0) {
        if (bound_d == 0) {
            if (add_c == 0)
                return (s32)(current + (u32)add_a);
        } else if (bound_b < bound_d) {
            if (bound_d <= current)
                add_a = add_c;
            return (s32)(current + (u32)add_a);
        }
        if (bound_b <= current)
            add_c = add_a;
        result = (s32)(current + (u32)add_c);
    }
    return result;
}
