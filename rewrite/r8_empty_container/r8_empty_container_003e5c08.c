/* GT PSP EBOOT 0x003e5c08 - r8_empty_container_003e5c08 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_003e5c08(void)
{
    if (r8_ec_flag_00572a28 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572a28) != 0) {
        GT_STORE_P(r8_ec_obj_00572a34.next , (u8 *)&r8_ec_obj_00572a34 + 4u);
        r8_ec_obj_00572a34.extra = 0u;
        r8_ec_obj_00572a34.header = 0u;
        r8_ec_obj_00572a34.count = 0u;
        GT_STORE_P(r8_ec_obj_00572a34.link , (u8 *)&r8_ec_obj_00572a34 + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572a28);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_00167a28);
    }
    return &r8_ec_obj_00572a34;
}
