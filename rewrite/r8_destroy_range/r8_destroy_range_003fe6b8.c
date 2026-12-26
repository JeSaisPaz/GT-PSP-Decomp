/* GT PSP EBOOT 0x003fe6b8 - r8 destroy range 003fe6b8 */
#include "r8_destroy_range.h"

void r8_destroy_range_003fe6b8(R8DrElement4 *first, R8DrElement4 *last)
{
    for (; last != first; first++)
        r8_dr_target_002579ec(first);
}
