#include "Action.h"

RestoreSimulation::RestoreSimulation(): BaseAction(){};
void RestoreSimulation::act(Simulation &simulation) {
    if(!simulation.restore()) {
        error("No backup available");
    }
    else {
        complete();
    }
    
    simulation.addAction(this->clone());
};

RestoreSimulation * RestoreSimulation::clone() const {
    RestoreSimulation* rs = new RestoreSimulation();

    if(this->getStatus() == ActionStatus::COMPLETED)
        rs->complete();

    return rs;
};

const string RestoreSimulation::toString() const {
    return "restore simulation";
};