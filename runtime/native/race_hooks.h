/* Where the race asks the host what a mod changed (runtime/mod/api/race_hooks.hpp): gtts:physics, gtts:camera and
 * gtts:scene. The game's side is race_hooks.c. */
#ifndef GT_RACE_HOOKS_H
#define GT_RACE_HOOKS_H

#include "gt_guest_abi.h"

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    GT_RACE_FRAME,        /* a = organizer: a frame of the race screen begins */
    GT_RACE_GRID,         /* a = the cars' world, b = place: the game puts a car on the grid, for a race or its replay */
    GT_RACE_STEP,         /* a = session, b = the frame's step, c = gt_race_clock_part: how often to run the race now */
    GT_RACE_STEP_DONE,    /* a = session, b = the frame's step */
    GT_RACE_WORLD,        /* a = the cars' world: they are about to move */
    GT_RACE_WORLD_DONE,   /* a = the cars' world */
    GT_RACE_FALL,         /* a = car: its springs are worked out, its fall is next */
    GT_RACE_CAMERA,       /* a = camera, b = its controller: it has been moved */
    GT_RACE_LIGHT,        /* a = the light, fog and clear colour of the course, about to be used for a picture */
    GT_RACE_SKY,          /* a = something the depth is cleared behind, the sky: the list word for its colour, or 0 */
};
uint32_t GT_GUEST_ABI gt_native_race_hook(uint32_t point, uint32_t a, uint32_t b, uint32_t c);

#ifdef __cplusplus
}
#endif
#endif
