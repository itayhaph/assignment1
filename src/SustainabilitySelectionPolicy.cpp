#include "SelectionPolicy.h"
#include <string>
#include <vector>

SustainabilitySelection:: SustainabilitySelection(): lastSelectedIndex(0) {};

//last index variable will hold 0 only immediatly after construction,
//otherwise index variable will hold the index +1
const string SustainabilitySelection:: toString() const {
    if(lastSelectedIndex==0){
        return "Sustainbility selection: last selected index: " + lastSelectedIndex;
    }
    else{
        return "Sustainbility selection: last selected index: " + (lastSelectedIndex-1);
    }
};

SustainabilitySelection* SustainabilitySelection::clone() const {
    SustainabilitySelection* other = new SustainabilitySelection();
    other->lastSelectedIndex = this->lastSelectedIndex;
    return other;
};

//the function assumes that at least 1 economy facility exists
//the function will always choose a facilty (returns to beginning of vector if finishes iteration) 
const FacilityType& SustainabilitySelection:: 
selectFacility(const vector<FacilityType> &facilitiesOptions) {
    for(std::size_t i=lastSelectedIndex; i<= facilitiesOptions.size(); i++) {
        //go to beginning of vector after full iteration
        if(i==facilitiesOptions.size()){
            i=0;
        }
        if(facilitiesOptions[i].getCategory() == FacilityCategory::ENVIRONMENT) {
            lastSelectedIndex=i+1;
            return facilitiesOptions[lastSelectedIndex-1];
        }
    }
    return facilitiesOptions[lastSelectedIndex-1];
};

const string SustainabilitySelection:: stringForm() const{
    return "env";
}