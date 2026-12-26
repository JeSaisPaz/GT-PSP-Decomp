/* GT PSP EBOOT 0x0003645c - Load the menu-data tables once. */
#include "specdb.h"

void mspecdb_load_menu_info(void)
{
    if (!specdb_menu_loaded_004dec20) {
        specdb_core_menu_load_a();
        specdb_core_menu_load_b();
        specdb_menu_loaded_004dec20 = 1;
    }
}
