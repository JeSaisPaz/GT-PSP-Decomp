/* GT PSP EBOOT 0x003ff524 - r8_empty_container_003ff524 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_003ff524(void)
{
    if (r8_ec_flag_00572dd0 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572dd0) != 0) {
        GT_STORE_P(r8_ec_obj_00572ddc.next , (u8 *)&r8_ec_obj_00572ddc + 4u);
        r8_ec_obj_00572ddc.extra = 0u;
        r8_ec_obj_00572ddc.header = 0u;
        r8_ec_obj_00572ddc.count = 0u;
        GT_STORE_P(r8_ec_obj_00572ddc.link , (u8 *)&r8_ec_obj_00572ddc + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572dd0);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_001cc348);
    }
    return &r8_ec_obj_00572ddc;
}
