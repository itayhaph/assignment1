#include "Facility.h"
#include <string>
#include <vector>
using std::string;
using std::vector;
        
//Constructor  receiving all fields
Facility::Facility(const string &name, const string &settlementName, const FacilityCategory category, 
                    const int price, const int lifeQuality_score, const int economy_score, const int environment_score):
    FacilityType(name, category, price,lifeQuality_score, economy_score, environment_score), settlementName(settlementName),
        status(FacilityStatus::UNDER_CONSTRUCTIONS), timeLeft(price)
    {
    };

//Constructor receiving FaciltiyType and fields unique to Fascility  
Facility::Facility(const FacilityType &type, const string &settlementName):
    FacilityType(type.getName(), type.getCategory(), type.getCost(),type.getLifeQualityScore(), type.getEconomyScore(),
    type.getEnvironmentScore()), settlementName(settlementName),status(FacilityStatus::UNDER_CONSTRUCTIONS), timeLeft(price)
{
};

const int Facility::getTimeLeft() const{
    return timeLeft;
};

const string & Facility:: getSettlementName() const{
    return settlementName;
};

void Facility:: setStatus(FacilityStatus status) {
    this->status = status;
};

const FacilityStatus& Facility:: getStatus() const{
    return status;
};

const string Facility:: toString() const {
    string print = name;
    if(category == FacilityCategory::LIFE_QUALITY)
        print += " 0 ";
    else if(category == FacilityCategory::ECONOMY)
        print += " 1 ";
    else print += " 2 ";

    print.append(std::to_string(price) + " ");
    print.append(std::to_string(lifeQuality_score) + " ");
    print.append(std::to_string(economy_score) + " ");
    print.append(std::to_string(environment_score) + " ");

    // maybe add rest of the fields
    if(status == FacilityStatus::UNDER_CONSTRUCTIONS)
        print += "under construction";
    else print += "operational";

    return print;
};

// this function will be called only if the facility status is under construction
// the function advances the day in the simulation for current facility and changes its status if necessary
FacilityStatus Facility:: step() {
    if(timeLeft==1) {
        status = FacilityStatus::OPERATIONAL;
    }

    timeLeft--;
    return status;
};

