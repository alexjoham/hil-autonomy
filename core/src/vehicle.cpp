#include "hil/vehicle.hpp"
#include "hil/angle.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>

using namespace hil;

namespace {
    
    /**
     * advances the VehicleState s by the rate * h. Heading is wrapped into [-pi, pi]
     * @returns the new VehicleState
     */
    VehicleState advance(const VehicleState& s, const VehicleState& rate, double h) {
        const double x_new = s.x + rate.x * h;
        const double y_new = s.y + rate.y * h;
        const double heading_new = wrap_angle(s.heading + rate.heading * h);
        const double speed_new = s.speed + rate.speed * h;
        
        return VehicleState{.x = x_new, .y = y_new, .heading = heading_new, .speed = speed_new};
    }

    VehicleState weighted_average(const VehicleState& k1, const VehicleState& k2, const VehicleState& k3, const VehicleState& k4) {
        const double x_weig_avg = (k1.x + 2.0 * k2.x + 2.0 * k3.x + k4.x) / 6.0;
        const double y_weig_avg = (k1.y + 2.0 * k2.y + 2.0 * k3.y + k4.y) / 6.0;
        const double heading_weig_avg = (k1.heading + 2.0 * k2.heading + 2.0 * k3.heading + k4.heading) / 6.0;
        const double speed_weig_avg = (k1.speed + 2.0 * k2.speed + 2.0 * k3.speed + k4.speed) / 6.0;

        return VehicleState{.x = x_weig_avg, .y = y_weig_avg, .heading = heading_weig_avg, .speed = speed_weig_avg};
    }
} // namespace


VehicleState hil::derivative(const VehicleState& s, const VehicleInput& u, const VehicleParams& p) {
    assert(p.wheelbase > 0);
    assert(p.max_steering >= 0);
    const double steering_clamped = std::clamp(u.steering, -p.max_steering, p.max_steering);

    const double x_dot = s.speed * std::cos(s.heading);
    const double y_dot = s.speed * std::sin(s.heading);
    const double heading_dot = (s.speed / p.wheelbase) * std::tan(steering_clamped);
    const double speed_dot = u.acceleration;
    return VehicleState{.x = x_dot, .y = y_dot, .heading = heading_dot, .speed = speed_dot};
}

VehicleState hil::step_euler(const VehicleState& s, const VehicleInput& u, const VehicleParams& p, double dt) {
    return advance(s, derivative(s, u, p), dt);
}

VehicleState hil::step_rk4(const VehicleState& s, const VehicleInput& u, const VehicleParams& p, double dt) {
    const VehicleState k1 = derivative(s, u, p);
    const VehicleState k2 = derivative(advance(s, k1, dt / 2.0), u, p);
    const VehicleState k3 = derivative(advance(s, k2, dt / 2.0), u, p);
    const VehicleState k4 = derivative(advance(s, k3, dt), u, p);
    return advance(s, weighted_average(k1, k2, k3, k4), dt);
}
