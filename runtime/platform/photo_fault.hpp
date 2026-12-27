#pragma once

namespace gt::platform {

// Why there is no photo.
enum class PhotoFault {
    None,
    NoPicture,  // nothing was drawn that could be drawn again
    TooLarge,   // for the graphics card
    Memory,     // the computer's
    Write,      // no such folder, no right to write there, or a full disk
};

} // namespace gt::platform
