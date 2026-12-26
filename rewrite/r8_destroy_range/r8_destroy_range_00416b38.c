/* GT PSP EBOOT 0x00416b38 - r8 destroy range 00416b38 */
#include "r8_destroy_range.h"

void r8_destroy_range_00416b38(R8DrElement4 *first, R8DrElement4 *last)
{
    for (; last != first; first++)
        r8_dr_target_002579ec(first);
}
