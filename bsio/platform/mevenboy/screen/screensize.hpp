#if !defined(SCREENSIZE_H)
#define SCREENSIZE_H

namespace screen_impl
{

/* TODO this is defined by the hardware screen actually used, and should therefore
   be controlled via a build configuration...

   Just thinking ahead to when I finally wire in that larger SPI display I have lying around.
 */
constexpr uint32_t PHYSICAL_WIDTH_PIXELS{240U};
constexpr uint32_t PHYSICAL_HEIGHT_PIXELS{320U};

} // namespace screen_impl
#endif