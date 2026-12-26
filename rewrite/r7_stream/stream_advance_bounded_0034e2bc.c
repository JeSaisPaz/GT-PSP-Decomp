/* GT PSP EBOOT 0x0034e2bc - advance a bounded counter by one of two increments */
#include "r7_stream.h"

void stream_advance_bounded_0034e2bc(u32 *value_ptr, s32 add_a, u32 bound_b, s32 add_c, u32 bound_d)
{
    u32 current;
    u32 result;

    current = *value_ptr;
    result = 0;
    if (current != 0) {
        if (bound_d == 0) {
            if (add_c == 0) {
                result = current + (u32)add_a;
            } else {
                if (bound_b <= current)
                    add_c = add_a;
                result = current + (u32)add_c;
            }
        } else if (bound_b < bound_d) {
            if (bound_d <= current)
                add_a = add_c;
            result = current + (u32)add_a;
        } else {
            if (bound_b <= current)
                add_c = add_a;
            result = current + (u32)add_c;
        }
    }
    *value_ptr = result;
}
