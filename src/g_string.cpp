#include "types/g_string.h"

bool  gstd::String::ModChar(char new_letter, size_t index)
{
    if(!isValidObject || new_letter == '\0' || string.size == 0 || index >= string.size)
        return false;

    string.character[index] = new_letter;
    return true;
}

size_t gstd::String::GetSize() const
{
    return string.size;
}

void gstd::String::HandleMemcpy(void* dest, const void* src, size_t size, bool isAdditive = false){
    memcpy(dest, src, size);//the end operator is automatically copied from the other 

    size_t newSize = size;

    if(isAdditive)
        newSize +=string.size;

    string.size = newSize;
    string.character[string.size] = '\0';
}
//====================================Concat String===============================================
void gstd::String::Concat(const String& other){
    
    //object invariants are handled by the concat operator

    size_t newSize = string.size + other.GetSize();

    if(ShouldRealloc(newSize))
        return;

    HandleMemcpy(string.character + string.size, other.GetString(), newSize - string.size , true);
    return;
}

void gstd::String::Concat(const char* other){
    //object invariants are handled by the concat operator

    size_t newSize = string.size + strlen(other);

    if(ShouldRealloc(newSize))
        return;
    
    HandleMemcpy(string.character + string.size, other, newSize - string.size, true);
    return;
}

void gstd::String::Concat(const char& other){
    //object invariants are handled by the concat operator

    size_t newSize = string.size + 1;
    
    if(ShouldRealloc(newSize))
        return;
    
    HandleMemcpy(string.character + string.size, &other, 1, true);
    return;
}
//================================================================================================

//====================================Copy String=================================================
void gstd::String::CopyString(const String& other)
{
    //object invariants are handled by the cpy operator
    size_t newSize = other.GetSize();//cache it

    if(FlushCdt(other.GetSize()==0))
        return;

    if(ShouldRealloc(newSize)){
        return;
    }
    HandleMemcpy(string.character, other.GetString(), newSize);
    return;
}

void gstd::String::CopyString(const char *string_literal)
{   
    size_t newSize = 0;

    if(string_literal != nullptr)
        newSize = strlen(string_literal);//cache it

    if(FlushCdt(string_literal == nullptr || newSize == 0))
        return;

    if(ShouldRealloc(newSize)){
        return;
    }

    HandleMemcpy(string.character, string_literal, newSize);
    return;
}
//=================================================================================================

bool gstd::String::IsValid() const{
    return isValidObject;
}

const char* gstd::String::GetString() const{
    return string.character;
}

//==============================Safely Allocate and free mem=============================================
void gstd::String::HandleFree(){
    free(string.character);
    string.size = 0;
    m_buffer = 0;
    string.character = nullptr;
}

//only reallocs memory and updates the capacity, it doesn't touch the string's value(returns true when fails)
bool gstd::String::HandleRealloc(size_t new_size){
    char* temp = (char*)realloc(string.character, (new_size)*sizeof(char));

    if(temp ==  nullptr){
        allocSuccess = false;
        return true;
    }
        

    string.character = temp;
    m_buffer = new_size;

    allocSuccess = true;
    return false;
}

//returns true when it fails
bool gstd::String::HandleAlloc(size_t size){
    
    if(size == 0)
        return true;

    string.character = (char*)malloc(size*sizeof(char));

    if(string.character == nullptr){
       allocSuccess = false;
        return true;
    }

    allocSuccess = true;
    *string.character = '\0';
    string.size = 0;
    m_buffer = size;
    return false;
}
//=================================================================================================

bool gstd::String::FlushCdt(bool condition){ 
    
    if(!condition)
        return false;
    
    if(string.size != 0)
        FlushString();

    return true;    
}

void gstd::String::FlushString(){

    memset(string.character, 0, string.size+1);//remove the old null terminator (useless asf but I wanna do it anyway)

    *string.character = '\0';
    string.size = 0;
}

//returns true when it succeeds
bool gstd::String::Shrink(){

    if(!isValidObject)
        return false;

    if((string.size+1) == m_buffer)//cannot be bigger than its in mem size
        return true;
    
    if(HandleRealloc(string.size + 1))
        return false;

    return true;
}

bool gstd::String::ShouldRealloc(size_t newSize){
    if((newSize + 1) <= m_buffer)
        return false;

    if((HandleRealloc(newSize + 1)))
            return true;

    return false;
}

bool gstd::String::AllocStatus() const{
    return allocSuccess;
}

//constructors
gstd::String::String(const char *string_literal):m_buffer(0)
{
    isValidObject = false;

    size_t other_size = 0;
    if(string_literal != nullptr)
        other_size = strlen(string_literal);


    if(HandleAlloc(other_size + 1))//Handle Alloc Creates a string that looks like this  "\0"
        return;

    isValidObject = true;
    if(other_size != 0)//string already flushed, doing it agn is redundent
        CopyString(string_literal);

}

gstd::String::String(const String& other):m_buffer(0)
{
    isValidObject = false;
    if(HandleAlloc(other.GetSize() + 1)){
        return;
    }

    isValidObject = true;
    CopyString(other);
}

gstd::String::String():m_buffer(0)
{
    isValidObject = false;
    if(HandleAlloc(1)){
        return;
    }

    isValidObject = true;
}

gstd::String::~String()
{
    HandleFree();
}


template <typename T>
static gstd::String gstd::String::ToString(T var)
{
    gstd::String string;

    if constexpr(std::is_same_v<T, int>){
        
    }

    else if constexpr(std::is_same_v<T, double>||std::is_same_v<T, float>){

    }

    else if constexpr(std::is_same_v<T, bool>){
        if(var == true)
        {
            string = "true";
            return string;
        }

        string = "false";
        return string;
            
    }

    else if constexpr(std::is_same_v<T, char>){
        string += var;
    }
}

void convert(int t){
    while (t!=0){
        int v=t%10;
        t/=10;
    }
}

template gstd::String gstd::String::ToString<int>(int);
template gstd::String gstd::String::ToString<bool>(bool);
template gstd::String gstd::String::ToString<float>(float);
template gstd::String gstd::String::ToString<double>(double);
template gstd::String gstd::String::ToString<char>(char);