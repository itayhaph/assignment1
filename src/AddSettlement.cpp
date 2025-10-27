#include <string>
#include <vector>
#include "Action.h"
using namespace std;

AddSettlement::AddSettlement(const string &settlementName,SettlementType settlementType): BaseAction(), settlementName(settlementName),settlementType(settlementType) {};
void AddSettlement::act(Simulation &simulation) {
    if(simulation.isSettlementExists(settlementName)) {
        error("Settlement already exists");
    }
    else {
        //settlement doesnt already exist, perform action
        Settlement* s = new Settlement(settlementName,settlementType);
        simulation.addSettlement(s);
        complete();
    }
    //add action to log after completed/threw error
    simulation.addAction(this->clone());
};

AddSettlement * AddSettlement::clone() const {
    AddSettlement* ad = new AddSettlement(settlementName,settlementType);

    if(this->getStatus() == ActionStatus::COMPLETED)
        ad->complete();
        
    return ad;
};

const string AddSettlement::toString() const {
    string settlementTypeString;
    if(settlementType == SettlementType::VILLAGE)
        settlementTypeString = "village";
    else if(settlementType == SettlementType::CITY)
        settlementTypeString = "city";
    else settlementTypeString = "metropolis";
    return "settlement " + settlementName + " " + settlementTypeString + " " + stringFormOfStatus();
};