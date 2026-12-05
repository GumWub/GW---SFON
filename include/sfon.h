#pragma once

#include "types/g_string.h"

#include <variant>

namespace SFON{

    typedef std::variant<int, double, bool, gstd::String> Unit;

    class Chunk
    {
    private:
        
        gstd::String m_name;
        Unit m_data;

    public:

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
        Chunk(gstd::String name, Unit data);
        ~Chunk();
    };



    template <typename T>
    T Chunk::Cast(){
        
    }

    //compatible types
    template int Chunk::Cast<int>();
    template double Chunk::Cast<double>();
    template bool Chunk::Cast<bool>();
    template gstd::String Chunk::Cast<gstd::String>();



    template <typename T>
    T Chunk::Get()
    {

    }

    //compatible types
    template int Chunk::Get<int>();
    template double Chunk::Get<double>();
    template bool Chunk::Get<bool>();
    template gstd::String Chunk::Get<gstd::String>();



    template <typename T>
    void Chunk::Add(gstd::String, T value)
    {

    }

    //Compatible types
    template void Chunk::Add(gstd::String, int);
    template void Chunk::Add(gstd::String, double);
    template void Chunk::Add(gstd::String, bool);
    template void Chunk::Add(gstd::String, gstd::String);



    Chunk::Chunk(gstd::String name, Unit data):m_name(name), m_data(data)
    {
    }
    
    Chunk::~Chunk()
    {
    }

}