#include "Settlement.h"
#include <string>
#include <vector>
#include <iostream>

using namespace std;
using std::string;
using std::vector;


//Default Constructor
Settlement::Settlement(const string &name, SettlementType type):
name(name), type(type)
{
};

//The function receives no variables
//the function returns the name of the Settlement
const string&Settlement:: getName() const
{
    return name;
};

//the function receives no variables
//the function returns the settlement type
SettlementType Settlement:: getType() const{
    return type;
};

//the function receives no variables
//the function returns a String describing the Settlement
const string Settlement:: toString() const{
    string ty = "Name of Settlement: " + name + " of type: ";

    if(type == SettlementType::VILLAGE)
        ty += "village";
    else if(type == SettlementType::CITY)
        ty += "city";
    else ty += "metropolis";

    return ty;
};
