#include <iostream>
#include <vector>
#include <unordered_map>
#include <cstdlib>

class RandomizedSet {
public:
    RandomizedSet(){}

    // return true upon successful insertion, false if value is already in the set.
    bool insert(int val){
        if (mvals.count(val)) return false;

        vvals.push_back(val);
        mvals[val] = vvals.size()-1; // save the value and it's index in the vector (the current end)
        return true;
    }

    // return true if removed successfully, if the value wasn't there to begin with return false
    bool remove(int val){
        if (!mvals.count(val)) return false;

        if (mvals[val] != vvals.size()-1){
            int index = mvals[val];

            // switch the values of target index and last in the vector
            vvals[index] = vvals[vvals.size()-1];
            vvals[vvals.size()-1] = val;

            // update indices in the set
            //mvals[val] = vvals.size()-1; // not used
            mvals[vvals[index]] = index;
        }

        vvals.erase(vvals.begin() + vvals.size()-1);
        mvals.erase(val);

        return true;
    }

    // function only gets called when we have a value in the set
    int getRandom(){
        if (vvals.size() == 1) return vvals[0];
        int randIndex = rand() % (vvals.size());
        return vvals[randIndex];
    }
private:
    std::unordered_map<int, int> mvals; // unique value - index in vector 
    std::vector<int> vvals;
};


int main(){
    RandomizedSet();
    return 0;
}