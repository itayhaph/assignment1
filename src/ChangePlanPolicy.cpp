#include <string>
#include <vector>
#include "Action.h"
using namespace std;

ChangePlanPolicy::ChangePlanPolicy(const int planId, const string &newPolicy): BaseAction(), planId(planId),newPolicy(newPolicy){};
void ChangePlanPolicy::act(Simulation &simulation) {
    bool shouldError = false;
    //throw error if policy name is not valid
    if (newPolicy != "nve"  && newPolicy != "bal" && newPolicy != "eco" && newPolicy != "env" )
        shouldError = true;
    //throw error if plan already exists
    if(!simulation.isPlanExists(planId))   
         shouldError = true;
    //throw error if one of the obove is true, or if trying to change policy to current policy
    if(shouldError || newPolicy == simulation.getPlan(planId).getSelectionPolicy()->stringForm()) {
        error("cannot change selection policy");
    }
    
    else {
        SelectionPolicy * sp = nullptr;
        // create new Selction Policy
        if (newPolicy == "nve")
            sp = new NaiveSelection();
        if (newPolicy == "bal"){
            //get current scores 
            int ecoScore = simulation.getPlan(planId).getEconomyScore();
            int envScore = simulation.getPlan(planId).getEnvironmentScore();
            int lifeQScore = simulation.getPlan(planId).getlifeQualityScore();
            //get vector of impact of facilities under construction
            vector<int> impactVector = simulation.getPlan(planId).underConstructionImpact();
            sp = new BalancedSelection(lifeQScore + impactVector[0], ecoScore+impactVector[1] , envScore+ impactVector[2]);
        }
        if (newPolicy == "eco")
            sp = new EconomySelection();
        if (newPolicy == "env")
            sp = new SustainabilitySelection();
        //update selection policy
        simulation.getPlan(planId).setSelectionPolicy(sp);
        complete();
    }
    //add action to log after completed/threw error
    simulation.addAction(this->clone());
};
ChangePlanPolicy * ChangePlanPolicy::clone() const {
    ChangePlanPolicy* cpp = new ChangePlanPolicy(planId,newPolicy);
    return cpp;
};
const string ChangePlanPolicy::toString() const {
    return  "changePolicy " + to_string(planId) + " " + newPolicy + " " + stringFormOfStatus();
};