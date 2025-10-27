#include <vector>
#include "Facility.h"
#include "Plan.h"
#include "Settlement.h"
#include "SelectionPolicy.h"
using std::vector;
using namespace std;
#include <iostream>
#include <algorithm>

Plan::Plan(const int planId, const Settlement& settlement, SelectionPolicy* selectionPolicy,
         const vector<FacilityType>& facilityOptions):
         plan_id(planId), settlement(settlement),selectionPolicy(selectionPolicy),
         status(PlanStatus::AVALIABLE),
         facilities(),
         underConstruction(),
         facilityOptions(facilityOptions),
         life_quality_score(0), economy_score(0), environment_score(0)
         {};

// copy constructor
Plan::Plan(const Plan& other):
plan_id(other.plan_id), settlement(other.settlement),selectionPolicy(other.selectionPolicy->clone()),
status(other.status),
facilities(),
underConstruction(),
facilityOptions(other.facilityOptions),life_quality_score(other.life_quality_score), economy_score(other.economy_score), environment_score(other.environment_score){};

//destructor
Plan::~Plan(){
    // delete all facilities and under construction pointers that we created
    for(auto fac : facilities){
        delete fac;
    }

    for(auto facilityUC : underConstruction){
        delete facilityUC;
    }

    delete selectionPolicy;
}

// copy assignment operator
Plan& Plan::operator=(const Plan& other) {
    // we update non const variables
    if(this!=&other) {
        this->selectionPolicy = other.selectionPolicy;
        this->life_quality_score = other.life_quality_score;
        this->economy_score = other.economy_score;
        this->environment_score = other.environment_score;
        this->status = other.status;
        this->facilities = other.facilities;
        this->underConstruction = other.underConstruction;
    }

    return *this;
}

const int Plan:: getlifeQualityScore() const{
    return life_quality_score;
};

const int Plan:: getEconomyScore() const{
    return economy_score;
};

const int Plan:: getEnvironmentScore() const{
    return environment_score;
};

void Plan:: setSelectionPolicy(SelectionPolicy* selectionPolicy){
    delete this->selectionPolicy;
    this->selectionPolicy=selectionPolicy;
};

const vector<Facility*>& Plan::getFacilities() const{
    return facilities;
};

void Plan:: printStatus(){
    string s="Plan ID: " + to_string(plan_id) + "\n";
    s.append("Settlement Name: "+ settlement.getName());
    cout << s << endl;//print row 1
    if(status==PlanStatus::AVALIABLE){
        s="Plan Status: AVAILABLE";
    }
    else{
        s="Plan Status: BUSY";
    }
    cout << s << endl;//print row 2
    s="Selection Policy: "+ selectionPolicy->stringForm();
    cout << s << endl;//print row 3
    cout << "Life Quality Score: "+ to_string(life_quality_score) << endl;//print row 4
    cout << "Economy Score: "<< economy_score  << endl;//print row 5
    cout << "Environment Score: "<< environment_score  << endl;//print row 6
    for(std::size_t i=0; i<underConstruction.size();i++){
        s="Facility Name: " + underConstruction[i]->getName() + "\nFacility status: UNDER CONSTRUCTION";
        cout << s  << endl;//print all facilities under construction
    }
    
    for(std::size_t i=0; i<facilities.size();i++){
        s="Facility Name: " + facilities[i]->getName() + "\nfacility status: OPERATIONAL";
        cout << s  << endl;//print all OPERATIONAL facilities 
    }
};

void Plan:: step() {
    //if available add facility to construction
    while(PlanStatus::AVALIABLE==status)
    {
        Facility* fac= new Facility((*selectionPolicy).selectFacility(facilityOptions),settlement.getName());

        underConstruction.emplace_back(fac);
        //check if addition to construction changes availability
        if(static_cast<int>(underConstruction.size()-1)==static_cast<int>(settlement.getType())){
            status=PlanStatus::BUSY;
        }
    }

    // we changed the place of the line "status=PlanStatus::AVALIABLE;"
    //step for all facilities under construction
    for(std::size_t i=0; i<underConstruction.size();i++){
        underConstruction[i]->step();
        //check if step finishes construction
        if (underConstruction[i]->getStatus()==FacilityStatus::OPERATIONAL){
        //if so update status, and add to faciilities vector
            addFacility(underConstruction[i]);
            status=PlanStatus::AVALIABLE;
        }
    }

    //remove from construction operational facilities
    underConstruction.erase(
        remove_if(underConstruction.begin(), underConstruction.end(),[](Facility* f){return f->getStatus()==FacilityStatus::OPERATIONAL;}),underConstruction.end());
};

//facility finished construction: update score and add to necessary vector
void Plan:: addFacility(Facility* facility){
    facilities.emplace_back(facility);
    
    // update lifeQ score
    life_quality_score += facility->getLifeQualityScore();

    // update economy score
     economy_score += facility->getEconomyScore();

    // update env score
    environment_score += facility->getEnvironmentScore();
};

const string Plan:: toString() const{
    string s = "plan ID: " + to_string(plan_id) + "\n";
    s+= "settlement name: " + settlement.getName() + "\n";
    s+= "lifeQuality score: " + to_string(life_quality_score) + "\n";
    s+= "economy score: " + to_string(economy_score) + "\n"; 
    s+= "environment score: " + to_string(environment_score) + "\n";

    return s;
};

const SelectionPolicy* Plan::getSelectionPolicy() const {
    return selectionPolicy;
};

vector<int> Plan::underConstructionImpact(){
    vector<int> vecOfUnderConsImpact;
    //create vector containing impact of all 3 scores by facilities under construction
    vecOfUnderConsImpact.push_back(0);
    vecOfUnderConsImpact.push_back(0);
    vecOfUnderConsImpact.push_back(0);
    //for every facility under construction add its impact on score
    for(std::size_t i=0; i<underConstruction.size(); i++){
        vecOfUnderConsImpact[0]+=underConstruction[i]->getLifeQualityScore();
        vecOfUnderConsImpact[1]+=underConstruction[i]->getEconomyScore();
        vecOfUnderConsImpact[2]+=underConstruction[i]->getEnvironmentScore();
    }

    return vecOfUnderConsImpact;
};

