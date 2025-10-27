#include "Simulation.h"
#include <iostream>
#include <fstream>
#include <vector>
#include "Action.h"
#include "Auxiliary.h"
#include <algorithm> 
using std::vector;
using namespace std;

Simulation* simulationBackup = nullptr;

Simulation::Simulation(const string &configFilePath): isRunning(),planCounter(),actionsLog(),plans(),settlements(),facilitiesOptions()
{
    Auxiliary aux;
    planCounter = -1; // planCounter will equal plans_index + 1
    
    std::ifstream configFile(configFilePath); // Open the file for reading
    std::string line;
    
    while (std::getline(configFile, line)) { // Read the file line-by-line
        vector<string> lineArgs = aux.parseArguments(line);
        // if line in file represents a settlement, add to vector 
        if(lineArgs[0] == "settlement"){
            SettlementType st;
            if(lineArgs[2]=="0") st = SettlementType::VILLAGE;
            else if(lineArgs[2]=="1") st = SettlementType::CITY;
            else st = SettlementType::METROPOLIS;
            Settlement* s = new Settlement(lineArgs[1],st);
            settlements.emplace_back(s);
        }
        //line in file represents a facility add to vector
        else if(lineArgs[0] == "facility"){
            FacilityCategory ft;
            if(lineArgs[2]=="0") ft = FacilityCategory::LIFE_QUALITY;
            else if(lineArgs[2]=="1") ft = FacilityCategory::ECONOMY;
            else ft = FacilityCategory::ENVIRONMENT;
            FacilityType facil(lineArgs[1],ft, stoi(lineArgs[3]),
            stoi(lineArgs[4]),stoi(lineArgs[5]),stoi(lineArgs[6]));
            facilitiesOptions.emplace_back(facil);
        }
        //line in file represents plan
        else if(lineArgs[0] == "plan"){
            //create necessary selection policy
            SelectionPolicy* sp = nullptr;
            if (lineArgs[2] == "nve")
                sp = new NaiveSelection();
            if (lineArgs[2] == "bal")
                sp = new BalancedSelection(0, 0, 0);
            if (lineArgs[2] == "eco")
                sp = new EconomySelection();
            if (lineArgs[2] == "env")
                sp = new SustainabilitySelection();

            Plan p(planCounter+1,getSettlement(lineArgs[1]),sp,facilitiesOptions);
            //update id counter after creation
            planCounter++;
            plans.emplace_back(p);
         }
    }

    configFile.close(); // Close the file
};

void Simulation::start()
{
    open();
    BaseAction* action=nullptr;
    Auxiliary aux;

    while(isRunning){
        string userInput;
        std::getline(std::cin,userInput);
        vector<string> line = aux.parseArguments(userInput);
        if(line[0]== "step" && line.size() == 2){
            action = new SimulateStep(stoi(line[1]));
        }
        else if(line[0]== "plan" && line.size() == 3){
            action = new AddPlan(line[1],line[2]);
        }
        else if(line[0]=="settlement" && line.size() == 3){
            SettlementType type;
            bool isValidST=false;
            
            if(line[2]=="0") {
                type=SettlementType::VILLAGE;
                isValidST=true;
            }
            else if(line[2]=="1"){
                type=SettlementType::CITY;
                isValidST=true;
            }
            else if(line[2]=="2"){
                 type=SettlementType::METROPOLIS;
                 isValidST=true;
            }
            // only run action if settlement type is valid
            if(isValidST)
                action = new AddSettlement(line[1],type);
        }
        else if(line[0]=="facility" && line.size() == 7){
            FacilityCategory fc;
            bool isValidFC = false;
            if(line[2] == "0"){
                isValidFC = true;
                fc = FacilityCategory::LIFE_QUALITY;
            }
            else if(line[2] == "1"){
                isValidFC = true;
                fc = FacilityCategory::ECONOMY;
            }
            else if(line[2] == "2"){
                isValidFC = true;
                fc = FacilityCategory::ENVIRONMENT;
            }
            if (isValidFC)
                action = new AddFacility(line[1],fc,stoi(line[3]),stoi(line[4]),stoi(line[5]),stoi(line[6]));
        }
        else if(line[0]=="planStatus" && line.size() == 2){
            action = new PrintPlanStatus(stoi(line[1]));
        }
        else if(line[0]=="changePolicy" && line.size() == 3){
            action = new ChangePlanPolicy(stoi(line[1]),line[2]);
        }
        else if(line[0]=="log" && line.size() == 1){
            action = new PrintActionsLog();
        }
        else if(line[0] == "close" && line.size() == 1){
            action = new Close();
        }
        else if (line[0] == "backup" && line.size() == 1) {
            action = new BackupSimulation();
        }
        else if (line[0] == "restore" && line.size() == 1) {
            action = new RestoreSimulation();
        }

        if (action!=nullptr){
            action->act(*this);
            if(action->getStatus()!=ActionStatus::ERROR){
                cout << "\naction was succesful\n" <<endl;
            }

            delete action;
            action = nullptr;
        }
        else{
            cout << "\nerror action not created\n" <<endl;
        }
    }
};

// copy constructor
Simulation::Simulation(const Simulation &other): isRunning(other.isRunning), planCounter(other.planCounter),actionsLog(),plans(),settlements(),facilitiesOptions()
  {
    // plans and facilities options will be deep copied using copy constructor (called automatically by insertion into vector)
    for(std::size_t i=0; i< other.plans.size(); i++) {
        this->plans.emplace_back(other.plans[i]);
    }

    for(std::size_t i=0; i< other.facilitiesOptions.size(); i++) {
        this->facilitiesOptions.emplace_back(other.facilitiesOptions[i]);
    }

    //create new vectors with identical pointers to "snapshot this moment" (pointers will never be deleted during simulation)
    for(std::size_t i=0; i< other.actionsLog.size(); i++) {
        this->actionsLog.emplace_back(other.actionsLog[i]);
    }

    for(std::size_t i=0; i< other.settlements.size(); i++) {
        this->settlements.emplace_back(other.settlements[i]);
    }
  };

//destructor
Simulation:: ~Simulation(){
    for (BaseAction* action : actionsLog)
    {
        delete action;
    }

    for (Settlement* sett : settlements)
    {
        delete sett;
    }
};

// copy assignment operator
Simulation& Simulation::operator=(const Simulation &other){
    if(this!=&other){
        this->isRunning = other.isRunning;
        this->planCounter = other.planCounter;
        this->actionsLog = other.actionsLog;
        this->plans = other.plans;
        this->settlements = other.settlements;

        // initialise facilities options manually
        for(std::size_t i=0; i<other.facilitiesOptions.size();i++){
            this->facilitiesOptions.emplace_back(other.facilitiesOptions[i]);
        }
    }

    return *this;
};

// move constructor
Simulation::Simulation(Simulation &&other): isRunning(other.isRunning), planCounter(other.planCounter),
actionsLog(other.actionsLog),plans(other.plans),
settlements(other.settlements),facilitiesOptions(other.facilitiesOptions){};

// move assignment operator
Simulation & Simulation:: operator=(Simulation &&other){
    if(this!=&other){
        this->isRunning = other.isRunning;
        this->planCounter = other.planCounter;
        this->actionsLog = other.actionsLog;
        this->plans = other.plans;
        this->settlements = other.settlements;

        // initialise facilities options manually
        for(std::size_t i=0; i<other.facilitiesOptions.size();i++){
            this->facilitiesOptions.emplace_back(other.facilitiesOptions[i]);
        }
    }

    return *this;
};

void Simulation::addPlan(const Settlement &settlement, SelectionPolicy *selectionPolicy)
{
    Plan p(planCounter + 1, settlement, selectionPolicy, facilitiesOptions);
    p.printStatus();
    plans.push_back(p);
    planCounter++;
};

void Simulation::addAction(BaseAction *action)
{
    actionsLog.emplace_back(action);
};

bool Simulation::addSettlement(Settlement *settlement)
{
    settlements.emplace_back(settlement);
    return true;
};

bool Simulation::addFacility(FacilityType facility)
{
    facilitiesOptions.emplace_back(FacilityType(facility.getName(),facility.getCategory(),facility.getCost(),
    facility.getLifeQualityScore(),facility.getEconomyScore(),facility.getEnvironmentScore()));
    return true;
};

bool Simulation::isSettlementExists(const string &settlementName)
{
    for (std::size_t i = 0; i < settlements.size(); i++)
    {
        if (settlements[i]->getName() == settlementName)
            return true;
    }
    return false;
};

bool Simulation::isFacilityExists(const string &facilityName)
{
    for (std::size_t i = 0; i < facilitiesOptions.size(); i++)
    {
        if (facilitiesOptions[i].getName() == facilityName)
            return true;
    }
    return false;
};

bool Simulation::isPlanExists(int planID)
{
    if (planCounter < planID)
        return false;
    return true;
};

// we assume this func only being called when the settlement exists
Settlement& Simulation::getSettlement(const string &settlementName)
{
    for (std::size_t i = 0; i < settlements.size(); i++)
    {
        if (settlementName == settlements[i]->getName())
            return *settlements[i];
    }

    // return last
    return *settlements[settlements.size()-1];
};

// we assume this func only being called when the plan is exist
Plan &Simulation::getPlan(const int planID)
{
    return plans[planID];
};

vector<BaseAction *> &Simulation::getActions()
{
    return actionsLog;
};

void Simulation::step()
{
    for (std::size_t i = 0; i < plans.size(); i++)
    {
        plans[i].step();
    }
};

void Simulation::close()
{
    isRunning = false;
    // printing plans details
    for (std::size_t i = 0; i < plans.size(); i++)
    {
        cout << plans[i].toString() << endl;
    }
};

void Simulation::open() {
    isRunning = true;
    cout << "The simulation has started" << endl;
};

void Simulation::backup() {
    // checking if its not the first backup
    if(simulationBackup!=nullptr){
        // keeping the pointers in the heap but clearing the vector
        simulationBackup->settlements.clear();
        simulationBackup->actionsLog.clear();

        // deleting the objects of the last backup
        simulationBackup->facilitiesOptions.clear();
        simulationBackup->plans.clear();
        delete simulationBackup;
    }
    
    simulationBackup = new Simulation(*this);
};

bool Simulation::restore() {
    // if no backup is availabe return false
    if(simulationBackup == nullptr) {
        return false;
    }
    //deleting pointers from action log and settlements to avoid memory leak
    for (std::size_t i=simulationBackup->getActions().size();i<actionsLog.size();i++){
        delete actionsLog[i];
    } 
    for (std::size_t i=simulationBackup->getSettlements().size();i<settlements.size();i++){
        delete settlements[i];
    }
    //delete all objects from vectors
    plans.clear();
    facilitiesOptions.clear();

    // updating 'this' to be the snapshot backup
    *this = *simulationBackup;
    return true;
};

vector<Settlement*>& Simulation::getSettlements(){
    return settlements;
};
