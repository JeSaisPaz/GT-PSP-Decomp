/* GT PSP EBOOT 0x002d0050 - call the callback at +0x0c with its stored argument. */
#include "r6_scene.h"

void r6_scene_callback_call(R6SceneCallbackCall *cb)
{
    void (*fn)(u32, R6SceneCallbackCall *) = GT_LOAD_FN(GtFn_R6SceneCallbackCall_fn, cb->fn);

    if (fn != 0)
        fn(cb->field_10, cb);
}
