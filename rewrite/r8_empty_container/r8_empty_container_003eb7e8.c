/* GT PSP EBOOT 0x003eb7e8 - r8_empty_container_003eb7e8 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_003eb7e8(void)
{
    if (r8_ec_flag_00572ae0 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572ae0) != 0) {
        GT_STORE_P(r8_ec_obj_00572aec.next , (u8 *)&r8_ec_obj_00572aec + 4u);
        r8_ec_obj_00572aec.extra = 0u;
        r8_ec_obj_00572aec.header = 0u;
        r8_ec_obj_00572aec.count = 0u;
        GT_STORE_P(r8_ec_obj_00572aec.link , (u8 *)&r8_ec_obj_00572aec + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572ae0);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_001802c4);
    }
    return &r8_ec_obj_00572aec;
}
