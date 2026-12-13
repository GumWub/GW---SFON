#pragma once

#include "types/g_string.h"
#include <type_traits>
#include <optional>
#include <variant>
#include <typeindex>
#include <any>

//Dumb Container -- No input Sanitizer no nothing
namespace SFON{

    class Unit
    {
    private:

        gstd::String m_name;
        std::any m_data;

    public:

        gstd::String GetName() const;
        std::type_index GetDataType() const;

        template <typename T>
        std::optional<T> GetIf() const;//strong typed version of Get

        gstd::String GetString() const;//return the child as a string format

        void Modify(std::any value);

        void Rename(gstd::String name);

        //constructor      
        Unit(gstd::String name, std::any data);
    };

    template <typename T>
    std::optional<T> Unit::GetIf() const{
        if(typeid(T)!=m_data.type())
            return std::nullopt;

        return std::any_cast<T>(m_data);
    }//Return the Same Type that the user has stored here -- cannot convert type unless you delete the entire thing and recreate it -- no hard operations on day one
}