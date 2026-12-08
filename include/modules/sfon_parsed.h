#pragma once

#include "types/unit.h"
#include <vector>

//TODO: separate header from implementation
namespace SFON{

class sfon_parsed{

private:
    std::vector<Unit> units;
    Unit* current_element;

    
    void SelectElement();

public:

    template <typename T>
    void AddElement(gstd::String name, T data);
    void DeleteElement();
    bool FindElement(size_t index);
    bool FindElement(gstd::String name);

    //constructor
    sfon_parsed();
};

template <typename T>
void sfon_parsed::AddElement(gstd::String name, T data)
{
    std::vector<Unit>::iterator it = std::lower_bound(it = 
        units.begin(), 
        units.end(),
        name,
        [](const Unit& element, const gstd::String& name){
            return (element.GetName() < name);
        }
    );

    it = units.emplace(it, Unit(name, data));

    current_element = &(*it);//will always point to the new element
}

template void sfon_parsed::AddElement(gstd::String, int);
template void sfon_parsed::AddElement(gstd::String, bool);
template void sfon_parsed::AddElement(gstd::String, double);
template void sfon_parsed::AddElement(gstd::String, gstd::String);

void sfon_parsed::DeleteElement()
{
    std::vector<Unit>::iterator it = units.begin() + (current_element - units.data());

    units.erase(it);
    
    if(units.empty()){
        current_element = nullptr;
        return;
    }

    current_element = units.data();
}
bool sfon_parsed::FindElement(size_t index){
    if(index >= units.size())
        return false;

    current_element = &units[index];
    return true;
}
bool sfon_parsed::FindElement(gstd::String name)
{
    std::vector<Unit>::iterator it = std::lower_bound(
        units.begin(),
        units.end(),
        name,
        [](const Unit& element, const gstd::String& name){
            return element.GetName() < name;
        }
    );

    if(it == units.end() || (*it).GetName() != name)
        return false;

    current_element = &(*it);
    return true;
}

sfon_parsed::sfon_parsed(){}
}