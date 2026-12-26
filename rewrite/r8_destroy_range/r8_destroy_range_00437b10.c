/* GT PSP EBOOT 0x00437b10 - r8 destroy range 00437b10 */
#include "r8_destroy_range.h"

void r8_destroy_range_00437b10(R8DrElement4 *first, R8DrElement4 *last)
{
    for (; last != first; first++)
        r8_dr_target_002579ec(first);
}
