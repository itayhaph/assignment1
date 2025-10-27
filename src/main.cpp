#include "Simulation.h"
#include "Settlement.h"
#include <iostream>
using namespace std;

int main(int argc, char** argv){
    if(argc!=2){
        cout << "usage: simulation <config_path>" << endl;
        return 0;
    }

    string configurationFile = argv[1];
    Simulation simulation(configurationFile);
    simulation.start();
   
   // closure
    if(simulationBackup!=nullptr){
        simulationBackup->getActions().clear();
        simulationBackup->getSettlements().clear();

    	delete simulationBackup;
    	simulationBackup = nullptr;
    }
    return 0;
}