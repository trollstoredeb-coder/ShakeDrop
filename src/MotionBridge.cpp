#import <Foundation/Foundation.h>
#import <CoreMotion/CoreMotion.h>
#include "MotionBridge.hpp"
#include <algorithm>
#include <atomic>
#include <cmath>

namespace {
CMMotionManager* s_manager = nil;
std::atomic<float> s_peakMagnitude{0.f};
}

namespace shakedrop {
void startMotionUpdates() {
    if (s_manager && s_manager.accelerometerActive) return;
    s_manager = [[CMMotionManager alloc] init];
    s_manager.accelerometerUpdateInterval = 1.0 / 30.0;

    NSOperationQueue* queue = [NSOperationQueue mainQueue];
    [s_manager startAccelerometerUpdatesToQueue:queue
                                    withHandler:^(CMAccelerometerData* data, NSError* error) {
        if (error || !data) return;
        const double x = data.acceleration.x;
        const double y = data.acceleration.y;
        const double z = data.acceleration.z;
        const float magnitude = static_cast<float>(
            std::sqrt(x*x + y*y + z*z)
        );
        // A still phone is near 1g. Store only motion above the gravity baseline.
        const float shake = std::max(0.f, std::abs(magnitude - 1.f));
        float old = s_peakMagnitude.load();
        while (shake > old && !s_peakMagnitude.compare_exchange_weak(old, shake)) {}
    }];
}

void stopMotionUpdates() {
    if (s_manager) {
        [s_manager stopAccelerometerUpdates];
        s_manager = nil;
    }
}

float consumeShakeMagnitude() {
    return s_peakMagnitude.exchange(0.f);
}
}
