#pragma once

#include "types/unit.h"
#include "modules/registry.h"
#include "grammar.h"
#include <any>
#include <vector>
#include <algorithm>

//TODO: separate header from implementation
namespace SFON{

class Dom{

private:
    std::vector<Unit> units;
    Unit* current_element;

    
    void CheckDuplicates(gstd::String& name);
    void SanitizeName(gstd::String& name);
    void Reposition();

public:
    const std::vector<Unit>& GetUnits() const;
    void AddElement(gstd::String name, std::any data);
    void DeleteElement();
    bool FindElement(size_t index);
    bool FindElement(gstd::String name);
    const Unit* GetElement();

    //constructor
    Dom();
};

void Dom::AddElement(gstd::String name, std::any data)
{
    if(!Registry::CheckExistance(data.type()))
        return;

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


void Dom::DeleteElement()
{
    std::vector<Unit>::iterator it = units.begin() + (current_element - units.data());

    units.erase(it);
    
    if(units.empty()){
        current_element = nullptr;
        return;
    }

    current_element = units.data();
}
bool Dom::FindElement(size_t index){
    if(index >= units.size())
        return false;

    current_element = &units[index];
    return true;
}
bool Dom::FindElement(gstd::String name)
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

Dom::Dom(){}
}