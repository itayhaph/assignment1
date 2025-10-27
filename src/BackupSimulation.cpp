#include <string>
#include <vector>
#include "Action.h"
using namespace std;

BackupSimulation::BackupSimulation(): BaseAction(){};

void BackupSimulation::act(Simulation &simulation) {
    simulation.backup();
    complete();
    simulation.addAction(this->clone());
};

BackupSimulation * BackupSimulation::clone() const {
    BackupSimulation* bs = new BackupSimulation();

    if(this->getStatus() == ActionStatus::COMPLETED)
        bs->complete();

    return bs;
};

const string BackupSimulation::toString() const {
    return "backup " + stringFormOfStatus();
};