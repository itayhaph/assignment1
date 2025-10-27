#include <string>
#include <vector>
#include "Action.h"
using namespace std;

AddPlan::AddPlan(const string &settlementName, const string &selectionPolicy) : BaseAction(), settlementName(settlementName), selectionPolicy(selectionPolicy) {};

void AddPlan::act(Simulation &simulation)
{
    // checking for valid settlement
    if (!simulation.isSettlementExists(settlementName))
    {
        error("Cannot create this plan");
    }
    else
    {
        SelectionPolicy *sp = nullptr;
        // checking if selection policy name is valid
        if (selectionPolicy == "nve")
            sp = new NaiveSelection();
        if (selectionPolicy == "bal")
            sp = new BalancedSelection(0, 0, 0);
        if (selectionPolicy == "eco")
            sp = new EconomySelection();
        if (selectionPolicy == "env")
            sp = new SustainabilitySelection();
        // if valid action is succesful, add plan
        if (sp != nullptr)
        {
            simulation.addPlan(simulation.getSettlement(settlementName), sp);
            complete();
        }
        else
        {
            error("Cannot create this plan");
        }
    }
    //add action to log after completed/threw error
    simulation.addAction(this->clone());
};

const string AddPlan::toString() const
{
    return "plan " + settlementName + " " + selectionPolicy + " " + stringFormOfStatus();
};

AddPlan* AddPlan::clone() const
{
    AddPlan * p = new AddPlan(settlementName, selectionPolicy);

    if(this->getStatus() == ActionStatus::COMPLETED)
        p->complete();
        
    return p;
};