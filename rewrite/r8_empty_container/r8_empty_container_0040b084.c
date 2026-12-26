/* GT PSP EBOOT 0x0040b084 - r8_empty_container_0040b084 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_0040b084(void)
{
    if (r8_ec_flag_00572fd0 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572fd0) != 0) {
        GT_STORE_P(r8_ec_obj_00572fdc.next , (u8 *)&r8_ec_obj_00572fdc + 4u);
        r8_ec_obj_00572fdc.extra = 0u;
        r8_ec_obj_00572fdc.header = 0u;
        r8_ec_obj_00572fdc.count = 0u;
        GT_STORE_P(r8_ec_obj_00572fdc.link , (u8 *)&r8_ec_obj_00572fdc + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572fd0);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_001fbf5c);
    }
    return &r8_ec_obj_00572fdc;
}
