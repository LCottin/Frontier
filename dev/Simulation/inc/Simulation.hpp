#ifndef __SIMULATION_HPP__
#define __SIMULATION_HPP__

#include "Time.hpp"

class Simulation
{
    public:
        void update(void);

    private:
        Time _time;
};

#endif /* __SIMULATION_HPP__ */
