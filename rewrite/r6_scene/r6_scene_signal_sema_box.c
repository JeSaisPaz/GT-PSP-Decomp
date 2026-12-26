/* GT PSP EBOOT 0x002e7930 - signal the sema stored at *box when the box is non-null. */
#include "r6_scene.h"

void r6_scene_signal_sema_box(R6SceneSemaBox *box)
{
    if (box != 0)
        (void)r6_scene_fn_00476a08(box->sema, 1u);
}
