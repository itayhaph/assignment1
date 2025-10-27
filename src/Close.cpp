#include <string>
#include <vector>
#include "Action.h"
using namespace std;

Close::Close(): BaseAction(){};
void Close::act(Simulation &simulation) {
    simulation.close();
};

Close * Close::clone() const {
    Close* c = new Close();
    
    if(this->getStatus() == ActionStatus::COMPLETED)
        c->complete();

    return c;
};

const string Close::toString() const {
    return "close";
};