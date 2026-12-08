#pragma once

#include <any>
#include <typeindex>

class type_conversion_registry{

public: 

    template <typename T>
    static T convert(std::any val, std::type_index index);
};