#include <string>
#include <vector>
#include "Action.h"
using namespace std;
#include <iostream>

PrintActionsLog::PrintActionsLog(): BaseAction(){};

void PrintActionsLog::act(Simulation &simulation) {
    //iterate over actions log and print tostring of each action
    vector<BaseAction*> ba = simulation.getActions();
    for(std::size_t i=0; i<ba.size();i++){
        cout << ba[i]->toString()<< endl;
    };
};

PrintActionsLog * PrintActionsLog::clone() const {
    PrintActionsLog* pal = new PrintActionsLog();

    if(this->getStatus() == ActionStatus::COMPLETED)
        pal->complete();

    return pal;
};

const string PrintActionsLog::toString() const {
    return "print actions log";
};