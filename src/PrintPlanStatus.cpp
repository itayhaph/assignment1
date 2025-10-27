#include <string>
#include <vector>
#include "Action.h"
using namespace std;

PrintPlanStatus::PrintPlanStatus(int planId): BaseAction(), planId(planId) { };

void PrintPlanStatus::act(Simulation &simulation) {
    if(!simulation.isPlanExists(planId)) {
        error("plan doesn't exist");
    }
    else {
        //plan exists perfrom action
        simulation.getPlan(planId).printStatus();
        complete();
    }
    //add action to log after completed/threw error
    simulation.addAction(this->clone());
};

PrintPlanStatus * PrintPlanStatus::clone() const {
    PrintPlanStatus* pp = new PrintPlanStatus(planId);

    if(this->getStatus() == ActionStatus::COMPLETED)
        pp->complete();

    return pp;
};

const string PrintPlanStatus::toString() const {
    return "plan status " +  to_string(planId) + " " + stringFormOfStatus();
};