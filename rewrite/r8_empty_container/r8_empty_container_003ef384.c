/* GT PSP EBOOT 0x003ef384 - r8_empty_container_003ef384 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_003ef384(void)
{
    if (r8_ec_flag_00572bd0 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572bd0) != 0) {
        GT_STORE_P(r8_ec_obj_00572bdc.next , (u8 *)&r8_ec_obj_00572bdc + 4u);
        r8_ec_obj_00572bdc.extra = 0u;
        r8_ec_obj_00572bdc.header = 0u;
        r8_ec_obj_00572bdc.count = 0u;
        GT_STORE_P(r8_ec_obj_00572bdc.link , (u8 *)&r8_ec_obj_00572bdc + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572bd0);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_00196784);
    }
    return &r8_ec_obj_00572bdc;
}
