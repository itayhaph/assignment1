#include "SelectionPolicy.h"
#include <string>
#include <vector>

//default constructor
NaiveSelection:: NaiveSelection(): lastSelectedIndex(0){};

// selecting the next facility in the facilty types vector
const FacilityType& NaiveSelection:: selectFacility(const vector<FacilityType>& facilitiesOptions) {
    // check the index bounds
    if(lastSelectedIndex< static_cast<int>(facilitiesOptions.size())){
        this->lastSelectedIndex++;
    }
    else{
        this->lastSelectedIndex=1;
    }
    return facilitiesOptions[lastSelectedIndex-1];
};

const string NaiveSelection:: toString() const {
    return "Naive selection, last index is:" + lastSelectedIndex;
};


//return new NaiveSelection pointer of cloned object
NaiveSelection* NaiveSelection:: clone() const {
    NaiveSelection* other = new NaiveSelection();
    (*other).lastSelectedIndex=this->lastSelectedIndex;
    return other;
};

const string NaiveSelection:: stringForm() const{
    return "nav";
};
