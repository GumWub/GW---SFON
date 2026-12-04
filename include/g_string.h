#pragma once

#include <string.h>
#include <stdlib.h>

//"OH GUMWUB YOU IDIOT USE STD STRINGS!!" I care about embeded systems programmers <3 (na I just need it for my radar (pio is cockblocking the std library))


//Rule: copying a nullptr returns an empty string, copying an invalid string is rejected

class String{
private:
        struct StringStr{
                char* character = nullptr;
                size_t size = 0;
        };

        StringStr string;
        bool isValidObject;

        void CopyString(const String& other);
        void CopyString(const char *string_literal);
        
        const char* GetString() const;
        size_t GetSize() const;
        const bool IsValid() const;

        void HandleFree();
        bool FlushString();
        bool HandleAlloc();
        bool FlushCdt(bool condition);
public:

        String& operator =(const String& other){
                if(!isValidObject || !other.IsValid())
                        return *this;


                //in case we were given the same objects
                if(this == &other)
                        return *this;

                CopyString(other);
                return *this;
        }
        String& operator =(const char *other){
                if(!isValidObject)
                        return *this;

                if(this->GetString() == other)
                        return *this;

                CopyString(other);
                return *this;
        }
        void ModChar(char new_letter, size_t index);//more atomic control


        //Contructor
        String(const char *string_literal);
        String(const String& other);


        //destructor
        ~String();
};
