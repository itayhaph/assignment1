#include "SelectionPolicy.h"
#include <string>
#include <vector>

//constructor
EconomySelection::EconomySelection():lastSelectedIndex(0){};

//the function assumes that at least 1 economy facility exists
//the function will always choose a facilty (returns to beginning of vector if finishes iteration) 
const FacilityType& EconomySelection:: selectFacility(const vector<FacilityType>& facilitiesOptions) {
    for(std::size_t i=lastSelectedIndex; i<=facilitiesOptions.size();i++){
        //go to beginning of vector after full iteration
        if(i==facilitiesOptions.size()){
            i=0;
        }
        if(facilitiesOptions[i].getCategory()==FacilityCategory::ECONOMY){
            lastSelectedIndex=i+1;
            return facilitiesOptions[(lastSelectedIndex-1)];
        }
    }
    return facilitiesOptions[(lastSelectedIndex-1)];
};

//last index variable will hold 0 only immediatly after construction,
//otherwise index variable will hold the index +1
const string EconomySelection:: toString() const {
    if(lastSelectedIndex==0){
        return "Economy selection: last selected index: " + lastSelectedIndex;
    }
    else{
        return "Economy selection: last selected index: " + (lastSelectedIndex-1);
    }
};

EconomySelection* EconomySelection::clone() const{
    EconomySelection* other = new EconomySelection();
    other->lastSelectedIndex=this->lastSelectedIndex;
    return other;
};

const string EconomySelection:: stringForm() const{
    return "eco";
}