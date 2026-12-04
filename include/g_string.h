#pragma once

#include <string.h>
#include <stdlib.h>

//"OH GUMWUB YOU IDIOT USE STD STRINGS!!" I care about embedded systems programmers <3 (na I just need it for my radar (pio is cockblocking the std library))


//Rule: copying a nullptr returns an empty string, copying an invalid string is rejected
//Creating a new String using an invalid string will swallow the error

class String{
private:
        struct StringStr{
                char* character = nullptr;
                size_t size = 0;
        };

        StringStr string;
        bool isValidObject;
        bool allocSuccess;//a boolean check for the status of the last allocation (unrelated to the other ops)

        size_t m_size;

        void CopyString(const String& other);
        void CopyString(const char *string_literal);
        
        const char* GetString() const;
        size_t GetSize() const;
        const bool IsValid() const;

        void HandleFree();
        void FlushString();
        bool HandleAlloc(size_t size);
        bool HandleRealloc(size_t new_size);
        bool FlushCdt(bool condition);
        
        bool ShouldRealloc(size_t otherSize);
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
        bool shrink();//shrink the string's size in mem
        bool AllocStatus() const;

        //Constructor
        String(const char *string_literal);
        String(const String& other);


        //destructor
        ~String();
};
