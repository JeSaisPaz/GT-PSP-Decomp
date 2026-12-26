/* GT PSP EBOOT 0x00403064 - r8_empty_container_00403064 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_00403064(void)
{
    if (r8_ec_flag_00572e48 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572e48) != 0) {
        GT_STORE_P(r8_ec_obj_00572e54.next , (u8 *)&r8_ec_obj_00572e54 + 4u);
        r8_ec_obj_00572e54.extra = 0u;
        r8_ec_obj_00572e54.header = 0u;
        r8_ec_obj_00572e54.count = 0u;
        GT_STORE_P(r8_ec_obj_00572e54.link , (u8 *)&r8_ec_obj_00572e54 + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572e48);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_001d773c);
    }
    return &r8_ec_obj_00572e54;
}
