#pragma once

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <type_traits>
#include <cmath>
//"OH GUMWUB YOU IDIOT USE STD STRINGS!!" I care about embedded systems programmers <3 (na I just need it for my radar (pio is cockblocking the std library))


//Rule: copying a nullptr returns an empty string, copying an invalid string is rejected
//Creating a new String using an invalid string will swallow the error

namespace gstd
{
class String{
private:
        struct StringStr{
                char* character = nullptr;
                size_t size = 0;
        };

        StringStr string;
        bool isValidObject;
        bool allocSuccess;//a boolean check for the status of the last allocation (unrelated to the other ops)

        size_t m_buffer;


        
        void CopyString(const String& other);
        void CopyString(const char *string_literal);

        void Concat(const String& other);
        void Concat(const char* other);
        void Concat(const char& other);

        bool IsInferior(const String& other) const;
        bool IsEqual(const String& other) const;

        //Getters
        const char* GetString() const;
        size_t GetSize() const;


        //Memory Handlers
        bool HandleAlloc(size_t size);
        bool HandleRealloc(size_t new_size);
        void HandleFree();

        //Helpers
        bool IsValid() const;
        void FlushString();
        bool FlushCdt(bool condition);
        bool ShouldRealloc(size_t otherSize);
        void HandleMemcpy(void* dest, const void* src, size_t size, bool isAdditive = false);
        void InvertString();
        void HandleNegative(bool isNegative, String& str);


        void itostr(int64_t value);
        void itostr(uint64_t value);
        void dtostr(double value, uint8_t precision);
public:

        String& operator =(const String& other){
                if(!isValidObject || !other.IsValid() || this == &other)
                        return *this;
        
                CopyString(other);
                return *this;
        }
        String& operator =(const char *other){
                if(!isValidObject || this->GetString() == other)
                        return *this;

                CopyString(other);
                return *this;
        }

        String& operator =(const char& other){
                if(!isValidObject)
                        return *this;

                CopyString("A");//Replace the entire string with an arbitrary 1 char string
                ModChar(other, 0);//replace the only char with our char :>
                return *this;
        }
        String& operator +=(const String& other){
                if(!isValidObject || !other.IsValid())
                        return *this;
                Concat(other);
                return *this;
        }
        String& operator +=(const char *other){
                if(!isValidObject || other == nullptr)
                        return *this;
                Concat(other);
                return *this;
        }
        String& operator +=(const char& other){
                if(!isValidObject)
                        return *this;
                Concat(other);
                return *this;
        }
        bool operator <(const String& other) const{
                if(!isValidObject || !other.IsValid())
                        return false;

                return IsInferior(other);
        }

        bool operator >(const String& other) const{
                if(!isValidObject || !other.IsValid())
                        return false;

                return (!(*this < other) && (*this != other));
        }

        bool operator >=(const String& other) const{
                if(!isValidObject || !other.IsValid())
                        return false;

                return !(*this < other);
        }

        bool operator <= (const String& other) const {
                if(!isValidObject || !other.IsValid())
                        return false;


                return ( (*this < other) || (*this == other) );
        }

        bool operator ==(const String& other) const{
                if(!isValidObject || !other.IsValid())
                        return false;

                return IsEqual(other);
        }

        bool operator !=(const String& other) const{
                if(!isValidObject || !other.IsValid())
                        return false;

                return !(*this == other);
        }


        
        bool ModChar(char new_letter, size_t index);//more atomic control
        bool Shrink();//shrink the string's size in mem
        bool IsEmpty();

        //acts like += for the string's buffer
        bool Grow(size_t size);
        bool AllocStatus() const;

        template <typename T>
        static String ToString(T var);

        //Constructor
        String(const char *string_literal);
        String(const char character);
        String(const String& other);
        String();


        //destructor
        ~String();
};
}