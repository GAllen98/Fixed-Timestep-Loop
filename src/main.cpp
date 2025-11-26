#include <iostream>
#include <chrono>


struct State
{
    double x;      // position
    double v;      // velocity
};

void integrate(State & state, double dt, double acceleration)
{
    // Semi-implicit Euler: update velocity, then position with updated velocity
    state.v = state.v + acceleration * dt;
    state.x = state.x + state.v * dt;
}

static void render(const State & state, double & t)
{
    std::cout << "t=" << t << "\tx=" << state.x << "\tv=" << state.v << std::endl;
}

int main() {
    using clock = std::chrono::steady_clock;

    double t = 0.0;
    const double dt = 1.0/90.0; // 90 Hz fixed timestep

    double force = 10.0;
    double mass = 1.0;
    const double acceleration = force / mass;

    std::chrono::time_point<clock> currentTime = clock::now();
    double accumulator = 0.0;
    double previousFrameTime = dt;

    State previousState;
    State currentState = { 0.0, 0.0 };

    int integrations = 0;

    while ( t < 10.0 )
    {
        std::chrono::time_point<clock> newTime = clock::now();
        double frameTime = std::chrono::duration<double>(newTime - currentTime).count(); // seconds
        currentTime = newTime;

        accumulator += frameTime;

        while ( accumulator >= dt )
        {
            previousState = currentState;
            integrate( currentState, dt, acceleration );
            integrations++;
            t += dt;
            accumulator -= dt;
        }

        const double alpha = accumulator / dt;

        State state;
        state.x = currentState.x * alpha + previousState.x * ( 1.0 - alpha );
        state.v = currentState.v * alpha + previousState.v * ( 1.0 - alpha );

        render( state, t );
    }
    std::cout << "integrations count: " << integrations << std::endl;
}