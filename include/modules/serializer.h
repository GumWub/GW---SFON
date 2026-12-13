#pragma once

#include "types/g_string.h"
#include "modules/dom.h"
#include "SFON Header.h"
#include "lexer.h"

class Serializer
{
private:
    gstd::String line;
    int indent_counter = 0;
    
    bool SerializeHeader();
    bool SerializeLine(const SFON::Unit& Unit);

public:
    void Serialize(const SFON::Dom& domModel);
};
