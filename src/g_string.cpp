#include "g_string.h"

void  String::ModChar(char new_letter, size_t index)
{
    if(!isValidObject || new_letter == '\0')
        return;

    if (string.size == 0 || index >= string.size)
        return;

    string.character[index] = new_letter;
}

size_t String::GetSize() const
{
    return string.size;
}

void String::CopyString(const String& other)
{
    //object invariants are handled by the cpy operator
    size_t newSize = other.GetSize();//cache it

    if(FlushCdt(other.GetSize()==0))
        return;

    if(ShouldRealloc(newSize)){
        if(HandleRealloc(newSize + 1))
            return;
    }
    string.size = newSize;
    strcpy(string.character, other.GetString());
    return;
}

void String::CopyString(const char *string_literal)
{   
    size_t newSize = 0;

    if(string_literal != nullptr)
        newSize = strlen(string_literal);//cache it

    if(FlushCdt(string_literal == nullptr || newSize == 0))
        return;

    if(ShouldRealloc(newSize)){
        if(HandleRealloc(newSize + 1))
            return;
    }

    string.size = newSize;
    strcpy(string.character, string_literal);
    return;
}

const bool String::IsValid() const{
    return isValidObject;
}

const char* String::GetString() const{
    return string.character;
}

//==============================Safely Allocate and free mem=============================================
void String::HandleFree(){
    free(string.character);
    string.size = 0;
    m_size = 0;
    string.character = nullptr;
}

//only reallocs memory and updates the in memory string size, it doesn't touch the string's value(returns true when fails)
bool String::HandleRealloc(size_t new_size){
    char* temp = (char*)realloc(string.character, (new_size)*sizeof(char));

    if(temp ==  nullptr){
        allocSuccess = false;
        return true;
    }
        

    string.character = temp;
    m_size = new_size;

    allocSuccess = true;
    return false;
}

//returns true when it fails
bool String::HandleAlloc(size_t size){
    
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
    m_size = size;
    return false;
}
//=================================================================================================

bool String::FlushCdt(bool condition){ 
    
    if(!condition)
        return false;
    
    if(string.size != 0)
        FlushString();

    return true;    
}

void String::FlushString(){

    *(string.character + string.size) = ' ';//remove the old null terminator (useless asf but I wanna do it anyway)

    *string.character = '\0';
    string.size = 0;
}

//returns true when it succeeds
bool String::shrink(){

    if(!isValidObject)
        return false;

    if((string.size+1) == m_size)//cannot be bigger than its in mem size
        return false;
    
    if(HandleRealloc(string.size + 1))
        return false;

    return true;
}

bool String::ShouldRealloc(size_t otherSize){
    if((otherSize + 1) > m_size)
        return true;

    return false;
}

bool String::AllocStatus() const{
    return allocSuccess;
}

//constructors
String::String(const char *string_literal):m_size(0)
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

String::String(const String& other):m_size(0)
{
    isValidObject = false;
    if(HandleAlloc(other.GetSize() + 1)){
        return;
    }

    isValidObject = true;
    CopyString(other);
}

String::~String()
{
    HandleFree();
}