/* GT PSP EBOOT 0x00426d88 - r8 destroy range 00426d88 */
#include "r8_destroy_range.h"

void r8_destroy_range_00426d88(R8DrElement4 *first, R8DrElement4 *last)
{
    for (; last != first; first++)
        r8_dr_target_002579ec(first);
}
