#pragma once

#include <typeindex>
#include"types/g_string.h"


struct Types{
    gstd::String typeName;
    std::type_index typeIndex;
    Classification clssficatn;
};

enum class Classification : uint8_t{
    variable,
    container
};

class Registry{

private:
    
    //Type HashMap
    //Name HashMap

public: 
    
    static std::type_index Convert(gstd::String typeName);
    static gstd::String Convert(std::type_index typeIndex);
    
    static bool CheckExistance(gstd::String typeName);
    static bool CheckExistance(std::type_index typeIndex);

};