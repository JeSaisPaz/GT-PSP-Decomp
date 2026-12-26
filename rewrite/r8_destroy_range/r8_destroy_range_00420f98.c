/* GT PSP EBOOT 0x00420f98 - r8 destroy range 00420f98 */
#include "r8_destroy_range.h"

void r8_destroy_range_00420f98(R8DrElement4 *first, R8DrElement4 *last)
{
    for (; last != first; first++)
        r8_dr_target_00265d68(first);
}
