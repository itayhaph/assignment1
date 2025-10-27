#include <string>
#include <vector>
#include "Action.h"
using namespace std;
#include <iostream>

BaseAction::BaseAction(): errorMsg(),status(ActionStatus::ERROR){};

ActionStatus BaseAction::getStatus() const {
    return status;
};

void BaseAction::complete(){
    this->status = ActionStatus::COMPLETED;
};

// error was thrown, update necessary fields
void BaseAction::error(string errorMsg){
    this->status = ActionStatus::ERROR;
    this->errorMsg = errorMsg;
    cout<< errorMsg << endl;
};

const string& BaseAction::getErrorMsg() const{
    return errorMsg;
};

//return a string form of enum Action status
const string BaseAction::stringFormOfStatus() const{
    string currentStatus = "COMPLETED";

    if(getStatus() == ActionStatus::ERROR) currentStatus = "ERROR";
    return currentStatus;
};