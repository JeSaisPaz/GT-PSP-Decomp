/* GT PSP EBOOT 0x0003649c - Unload the menu-data tables once. */
#include "specdb.h"

void mspecdb_unload_menu_info(void)
{
    if (specdb_menu_loaded_004dec20) {
        specdb_core_menu_unload_a();
        specdb_core_menu_unload_b();
        specdb_menu_loaded_004dec20 = 0;
    }
}
