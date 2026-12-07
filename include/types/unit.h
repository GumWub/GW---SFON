#pragma once

#include "types/g_string.h"


#include <type_traits>
#include <vector>
#include <variant>

namespace SFON{

    typedef std::variant<int, double, bool, gstd::String> UnitData;

    class Unit
    {
    private:

        gstd::String m_name;
        UnitData m_data;

    public:

        gstd::String GetName() const;

        template <typename T>
        void Add(gstd::String name, T value);

        template <typename T>
        T Get();

        template <typename T>
        T GetIf();

        template <typename T>
        T Cast();//convert to the type of your choice

        template <typename T>
        void Modify(T value);//

        template <typename T>
        void Modify(gstd::String name, T value);

        void Modify(gstd::String name);

        //constructor      
        template <typename T>  
        Unit(gstd::String name, T data);
        ~Unit();
    };



    template <typename T>
    T Unit::Cast(){

    }

    //compatible types
    template int Unit::Cast<int>();
    template double Unit::Cast<double>();
    template bool Unit::Cast<bool>();
    template gstd::String Unit::Cast<gstd::String>();



    template <typename T>
    T Unit::Get()
    {

    }

    //compatible types
    template int Unit::Get<int>();
    template double Unit::Get<double>();
    template bool Unit::Get<bool>();
    template gstd::String Unit::Get<gstd::String>();



    template <typename T>
    void Unit::Add(gstd::String, T value)
    {

    }

    //Compatible types
    template void Unit::Add(gstd::String, int);
    template void Unit::Add(gstd::String, double);
    template void Unit::Add(gstd::String, bool);
    template void Unit::Add(gstd::String, gstd::String);



    template <typename T>
    Unit::Unit(gstd::String name, T data):m_name(name), m_data(data)
    {
    }

    template Unit::Unit(gstd::String, int);
    template Unit::Unit(gstd::String, double);
    template Unit::Unit(gstd::String, bool);
    template Unit::Unit(gstd::String, gstd::String);
    
    Unit::~Unit()
    {
    }

}