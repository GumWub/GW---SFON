#pragma once

#include <typeindex>
#include"types/g_string.h"
#include"grammar.h"


struct Types{
    gstd::String typeName;
    std::type_index typeIndex;
    Classification clssficatn;
};

enum class Classification : non_terminal{
    variable = scalar,
    cntner = container
};

class Registry{

private:
    
    //Type HashMap
    //Name HashMap

public: 
    
    static std::type_index Convert(gstd::String typeName);

    static const std::optional<Types>& GetTypeData(std::type_index typeIndex);
    
    static bool CheckExistance(gstd::String typeName);
    static bool CheckExistance(std::type_index typeIndex);

};