#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include "MotionBridge.hpp"

using namespace geode::prelude;

// Initial integration point. This first scaffold starts Core Motion from the
// main menu. Full coverage of every GD menu requires additional scene/layer
// lifecycle hooks verified against the exact iOS SDK build.
class $modify(ShakeDropMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
#if defined(GEODE_IS_IOS)
        shakedrop::startMotionUpdates();
#endif
        return true;
    }
};

$on_mod(Loaded) {
#if defined(GEODE_IS_IOS)
    log::info("[ShakeDrop] iOS motion bridge initialized when the main menu loads.");
#else
    log::info("[ShakeDrop] This build target has no motion sensor bridge.");
#endif
}
