/* GT PSP EBOOT 0x00408820 - r8_empty_container_00408820 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_00408820(void)
{
    if (r8_ec_flag_00572f40 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572f40) != 0) {
        GT_STORE_P(r8_ec_obj_00572f68.next , (u8 *)&r8_ec_obj_00572f68 + 4u);
        r8_ec_obj_00572f68.extra = 0u;
        r8_ec_obj_00572f68.header = 0u;
        r8_ec_obj_00572f68.count = 0u;
        GT_STORE_P(r8_ec_obj_00572f68.link , (u8 *)&r8_ec_obj_00572f68 + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572f40);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_001f49d4);
    }
    return &r8_ec_obj_00572f68;
}
