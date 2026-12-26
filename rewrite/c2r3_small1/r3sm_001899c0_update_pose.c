/* GT PSP EBOOT 0x001899c0 - feed the gui pose angles to the update helper. */
#include "c2r3_small1.h"

void r3sm_001899c0_update_pose(R3GeoObject *obj)
{
    float angle_a = (float)obj->int_4a8 - obj->value_4b8 - (float)obj->int_4ac;
    r3_small_geo_00191064(obj, angle_a, (float)obj->int_4ac, (float)obj->int_4a8, 0.0f);
}
