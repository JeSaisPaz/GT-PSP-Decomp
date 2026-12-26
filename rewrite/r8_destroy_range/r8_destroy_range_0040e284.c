/* GT PSP EBOOT 0x0040e284 - r8 destroy range 0040e284 */
#include "r8_destroy_range.h"

void r8_destroy_range_0040e284(R8DrElement16 *first, R8DrElement16 *last)
{
    for (; last != first; first++)
        r8_dr_target_001f5b74(first);
}
