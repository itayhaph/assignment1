#include <string>
#include <vector>
#include "Action.h"
using namespace std;

SimulateStep::SimulateStep(const int numOfSteps): BaseAction(), numOfSteps(numOfSteps){};

void SimulateStep::act(Simulation &simulation) {
    // running num of steps times and using simualtions step func
    for (int i = 0; i < numOfSteps; i++)
    {
        simulation.step();
    }

    complete();
    simulation.addAction(this->clone());
};
 
const string SimulateStep::toString() const {
    return "simulateStep " + to_string(numOfSteps) + " " + stringFormOfStatus();
};

SimulateStep* SimulateStep::clone() const {
    SimulateStep* s = new SimulateStep(this->numOfSteps);

    if(this->getStatus() == ActionStatus::COMPLETED)
        s->complete();
        
    return s;
};