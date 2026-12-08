#pragma once

#include "types/g_string.h"

#include <type_traits>
#include <optional>
#include <variant>

//Dumb Container -- No input Sanitizer no nothing
namespace SFON{

    template <typename T>
    class Unit
    {
    private:

        gstd::String m_name;
        T m_data;

    public:

        gstd::String GetName() const;

        template <typename subT>
        subT Get();//casts to the type of your choice (There's a 99% chance that the program will Explode if you use it, so use it at your own risk)

        T GetIf();//strong typed version of Get

        void Modify(T value);

        void Rename(gstd::String name);

        //constructor      
        Unit(gstd::String name, T data);
    };

    template <typename T>
    gstd::String Unit<T>::GetName() const{
        return m_name;
    }
    
    template <typename T>
    template <typename subT>
    subT Unit<T>::Get()
    {
        return static_cast<subT>(m_data);//Fuck the user typa move 
    }

    template <typename T>
    T Unit<T>::GetIf(){
        return m_data;
    }//Return the Same Type that the user has stored here -- cannot convert type unless you delete the entire thing and recreate it -- no hard operations on day one

    template <typename T>
    void Unit<T>::Modify(T value)
    {
        m_data = value;//we don't give a single flying fuck about the data, it's the user's job to sanitize it
    }

    template <typename T>
    void Unit<T>::Rename(gstd::String name){

        //Reject Empty Name
        if(name.IsEmpty()){
            return;
        }
        m_name = name;
    }


    template <typename T>
    Unit<T>::Unit(gstd::String name, T data):
    m_name(name), 
    m_data(data)
    {
    }
}