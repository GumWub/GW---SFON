#pragma once

#include "types/g_string.h"
#include "modules/dom.h"
#include "SFON Header.h"


    constexpr int object_stack_size = 5;
    constexpr int line_stack_size = 6;
    constexpr int header_stack_size = 4;
    constexpr int id_stack_size = 3;


    //Tokens:
    constexpr char begin = '[';
    constexpr char end = ']';
    constexpr char isEqualTo = '=';
    constexpr char start_container = '{';
    constexpr char end_container = '}';
    constexpr char separator = ',';

class Serializer
{
private:
    gstd::String line;
    int indent_counter = 0;

    // Temporary solution, I'll need a proper lexer/Tokenizer later
    char object_stack [object_stack_size] = {'[',',',']','{', '}'};
    char line_stack [line_stack_size] = {'[',',',  ']', '=', '[', ']'};
    char header_stack[header_stack_size] = {'[',',',',',']'};
    char id_stack[id_stack_size] = {'[',',',']'};
    
    bool SerializeHeader();
    bool SerializeLine(const SFON::Unit& Unit);

public:
    bool Serialize(const SFON::Dom& domModel);
};

bool Serializer::SerializeHeader(){
    line = nullptr;//flush our string
    line += begin;
    line += PROGRAM_NAME; 
    line += ',';
    line += VERR_Name;
    line += ',';
    line += gstd::String::ToString(VERR);
    line += ']';
    line += "\n\n\n";
}

bool Serializer::SerializeLine(const SFON::Unit& Unit){
    line = nullptr;//flush our string
    line += '\t';
    line += '[';
    line += Unit.GetName();
    line += ',';
    line += Registry::Convert(Unit.GetDataType());
    line += ']';
    line += '=';
    line += '[';

    line += gstd::String::ToString(Unit.GetIf<int>());

}