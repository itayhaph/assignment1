#include "SelectionPolicy.h"
#include <string>
#include <vector>
using std::max;
using std::min;

BalancedSelection::BalancedSelection(int LifeQualityScore, int EconomyScore, int EnvironmentScore):
    LifeQualityScore(LifeQualityScore), EconomyScore(EconomyScore), EnvironmentScore(EnvironmentScore) {
    };

/**
 * this function receives a vector of facility types and chooses the facility type that will balance
 * the score in the best manner
 * 
*/
const FacilityType& BalancedSelection:: selectFacility(const vector<FacilityType>& facilitiesOptions) {
    // init all variables by first facility type
    int currMax,currMin,minDiff,minDiffTemp, minIndex=0;
    int currQualityScore = LifeQualityScore + facilitiesOptions[0].getLifeQualityScore();
    int currEconomyScore = EconomyScore + facilitiesOptions[0].getEconomyScore();
    int currEnvironmentScore = EnvironmentScore + facilitiesOptions[0].getEnvironmentScore();
    currMax = max(currQualityScore, max(currEconomyScore, currEnvironmentScore));
    currMin = min(currQualityScore, min(currEconomyScore, currEnvironmentScore));
    minDiff = currMax-currMin;
    minIndex = 0;

    // iterate over all facility types and find the optimal facilty type by balanced metrics
    for (std::size_t i=1; i < facilitiesOptions.size(); i++) {
        currQualityScore = LifeQualityScore + facilitiesOptions[i].getLifeQualityScore();
        currEconomyScore = EconomyScore + facilitiesOptions[i].getEconomyScore();
        currEnvironmentScore = EnvironmentScore + facilitiesOptions[i].getEnvironmentScore();
        currMax = max(currQualityScore, max(currEconomyScore, currEnvironmentScore));
        currMin = min(currQualityScore, min(currEconomyScore, currEnvironmentScore));
        minDiffTemp = currMax-currMin;

        if(minDiffTemp<minDiff)
        {
            minDiff = minDiffTemp;
            minIndex = i;
        }
    }
    //update scores after selection
    EconomyScore+=facilitiesOptions[minIndex].getEconomyScore();
    EnvironmentScore+=facilitiesOptions[minIndex].getEnvironmentScore();
    LifeQualityScore+=facilitiesOptions[minIndex].getLifeQualityScore();
    return facilitiesOptions[minIndex];
};

const string BalancedSelection:: toString() const {
    string print = "Balanced selection, qualityScore: ";
    print.append(std::to_string(LifeQualityScore) + " economy score: ");
    print.append(std::to_string(EconomyScore) + " environment score: ");
    print.append(std::to_string(EnvironmentScore) + " ");
    return print;
};


BalancedSelection * BalancedSelection:: clone() const{
    BalancedSelection* other = new BalancedSelection(this->LifeQualityScore, this->EconomyScore, this->EnvironmentScore);
    return other;
};

const string BalancedSelection:: stringForm() const{
    return "bal";
};