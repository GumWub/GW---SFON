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

    if(FlushCdt(other.GetSize()==0))
        return;


    size_t newSize = other.GetSize();//cache it
    char* temp = (char*)realloc(string.character, (newSize + 1)*sizeof(char));

    if(temp ==  nullptr)
        return;

    string.size = newSize;

    string.character = temp;

    strcpy(string.character, other.GetString());
    return;
}

const char* String::GetString() const{
    return string.character;
}

void String::CopyString(const char *string_literal)
{   
    size_t newSize;

    if(FlushCdt(string_literal == nullptr || (newSize = strlen(string_literal)) == 0))
        return;

    char* temp = (char*)realloc(string.character, (newSize+1)*sizeof(char));

    if(temp ==  nullptr)
        return;

    string.character = temp;
    string.size = newSize;
    
    strcpy(string.character, string_literal);
    return;
}

const bool String::IsValid() const{
    return isValidObject;
}


//Safely Allocate and free mem
void String::HandleFree(){
    free(string.character);
    string.size = 0;
    string.character = nullptr;
}

//returns true when it fails
bool String::HandleAlloc(){
    string.character = (char*)malloc(1*sizeof(char));

    if(string.character == nullptr)
        return true;

    *string.character = '\0';
    string.size = 0;
    return false;
}

//niggerliciously atrocious func name (returns false when it doesn't flush)
bool String::FlushCdt(bool condition){ 
    
    if(!condition)
        return false;
    
    if(string.size != 0)
        FlushString();//will fail the next check anyway (if it couldn't realloc here nothing guarantees that it will there)

    return true;    
}

//returns true when it fails
bool String::FlushString(){
    char* temp = (char*)realloc(string.character, sizeof(char));
    
    if(temp == nullptr)
        return true;

    string.character = temp;
    *string.character = '\0';
    string.size = 0;

    return false;
}

//constructors
String::String(const char *string_literal)
{
    isValidObject = false;

    if(HandleAlloc())//Handle Alloc Creates a string that looks like this  "\0"
        return;

    isValidObject = true;
    if(string_literal != nullptr)
        CopyString(string_literal);

}

String::String(const String& other)
{
    isValidObject = false;
    if(HandleAlloc()){
        return;
    }

    isValidObject = true;
    CopyString(other);
}

String::~String()
{
    HandleFree();
}