#pragma once
#include <string>
#include <vector>
#include "Facility.h"
#include "Plan.h"
#include "Settlement.h"
using std::string;
using std::vector;

class BaseAction;
class SelectionPolicy;

class Simulation {
    public:
        Simulation(const string &configFilePath);
        // rule of 5:
        Simulation(const Simulation& other);
        ~Simulation();
        Simulation& operator=(const Simulation& other);
        Simulation(Simulation&& other); 
        Simulation& operator=(Simulation&& other);
        void start();
        void addPlan(const Settlement &settlement, SelectionPolicy *selectionPolicy);
        void addAction(BaseAction* action);
        bool addSettlement(Settlement* settlement);
        //remember to deep copy so facility doesn't get deleted after activation frame closes
        bool addFacility(FacilityType facility);
        bool isSettlementExists(const string &settlementName);
        bool isFacilityExists(const string &facilityName);
        bool isPlanExists(int planID);
        Settlement &getSettlement(const string &settlementName);
        Plan &getPlan(const int planID);
        vector<BaseAction*>& getActions();
        vector<Settlement*>& getSettlements();
        void backup();
        void step();
        void close();
        void open();
        bool restore();

    private:
        bool isRunning;
        int planCounter; //For assigning unique plan IDs
        vector<BaseAction*> actionsLog;
        vector<Plan> plans;
        vector<Settlement*> settlements;
        vector<FacilityType> facilitiesOptions;
};

extern Simulation* simulationBackup;