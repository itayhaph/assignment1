#include <string>
#include <vector>
#include "Action.h"
using namespace std;

 AddFacility::AddFacility(const string &facilityName, const FacilityCategory facilityCategory,
 const int price, const int lifeQualityScore, const int economyScore, const int environmentScore): BaseAction(),facilityName(facilityName),
 facilityCategory(facilityCategory),price(price),lifeQualityScore(lifeQualityScore),economyScore(economyScore),environmentScore(environmentScore){};

void AddFacility::act(Simulation &simulation) {
    if(simulation.isFacilityExists(facilityName)){
        error("Facility already exists");
    }
    else{ 
        //if facility doesnt already exist, create a new facility and add it to simulation
        FacilityType fac(facilityName,facilityCategory,price,lifeQualityScore,economyScore,environmentScore);
        simulation.addFacility(fac);
        complete();
    }
    //add action to log after completed/threw error
    simulation.addAction(this->clone()); 
};

AddFacility * AddFacility::clone() const {
    AddFacility* fac = new AddFacility(facilityName,facilityCategory,price,lifeQualityScore,economyScore,environmentScore);

    if(this->getStatus() == ActionStatus::COMPLETED)
        fac->complete();
        
    return fac;
};

const string AddFacility::toString() const {
    return "facility " + facilityName + " " + to_string(static_cast<int>(facilityCategory)) + " " + to_string(price) +
     " " + to_string(lifeQualityScore) + " " + to_string(economyScore) + " " + to_string(environmentScore) + " " + stringFormOfStatus();
};