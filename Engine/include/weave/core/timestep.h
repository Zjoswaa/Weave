#ifndef WEAVE_TIMESTEP_H
#define WEAVE_TIMESTEP_H

namespace Weave {
    class Timestep {
    public:
        Timestep(float time = 0.f);

        [[nodiscard]] float get_seconds() const { return this->time; }
        [[nodiscard]] float get_milliseconds() const { return this->time * 1000.f; }

        operator float() const { return this->time; }

    private:
        float time;
    };
}

#endif
