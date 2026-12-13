#include "types/unit.h"

SFON::Unit::Unit(gstd::String name, std::any data):
m_name(name), 
m_data(data)
{
}    

gstd::String SFON::Unit::GetName() const
{
    return m_name;
}

void SFON::Unit::Modify(std::any value)
{
    m_data = value;//we don't give a single flying fuck about the data, it's the user's job to sanitize it
}

void SFON::Unit::Rename(gstd::String name){

    //Reject Empty Name
    if(name.IsEmpty())
        return;

    m_name = name;
}

std::type_index SFON::Unit::GetDataType() const{
    return m_data.type();
}