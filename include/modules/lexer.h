#pragma once

#include <any>
#include <fstream>
#include <iostream>
#include <variant>
#include <vector>
#include <algorithm>

#include "SFON Header.h"
#include "registry.h"
#include "dom.h"
#include "types/g_string.h"
#include "types/unit.h"
#include "interpreter/grammar.h"

//Token types
using terminal = char;
using non_terminal = char;
using optionals = char;//syntax elements that will be skipped
using operator_n = char;
using value = char;

operator_n NOT = '!';
operator_n AND = '&';
operator_n OR = '|';

non_terminal comment = 'm';

constexpr uint8_t MANY = 0;

class Token{
    gstd::String token;//convert the token to a string
    bool isLiteral;//js print it directly During Serialization || Get rid of it during parsing => string and terminal are literals

public:
    bool IsLiteral() const;
    char GetChar() const;

    Token(terminal token);
    Token(non_terminal token);
    Token(gstd::String str);
};

class Syntax{
    std::vector<Token> syntax;
    size_t m_index;

    void ResetIndex();
    void IncrementIndex();
public:
    //returns the current token and increments the index;
    const Token& GetToken() const;
    void ResetIndex();
    void EmplaceValues(std::vector<gstd::String> values);//replace the last value tokens by their actual value

    //Grammar_Rule rule cannot have 1 token only
    Syntax operator+=(const Token& other);
    Syntax operator+=(const Syntax& other);

    Syntax operator+(const Token& other);
    Syntax operator+(const Syntax& other);

    Syntax operator=(const Syntax& other);

    Syntax(const Syntax& token);
    Syntax(const Syntax& rule);
    Syntax();
};

Syntax operator+(const Token& lhs, const Token& rhs);
Syntax operator+(const Token& lhs, Syntax& rhs);

class Grammar_Rule{

    struct verity{
        non_terminal nt;
        Syntax t;
        char Operator;
        bool isOperator;
    };

    std::vector<verity> truth;
    size_t repet;

    void ResetIndex();
    void IncrementIndex();
public:
    //returns the current token and increments the index;
    const Token& GetToken() const;
    void ResetIndex();
    bool Verify();

    //Grammar_Rule rule cannot have 1 token only
    Grammar_Rule operator&(const Grammar_Rule& other);
    Grammar_Rule operator|(const Grammar_Rule& other);

    Grammar_Rule();
    Grammar_Rule(const non_terminal& nt, const Syntax& s, size_t repetition);
    Grammar_Rule(const Grammar_Rule& rule, size_t repetition);
};

class Lexer{
    size_t line;
    size_t column;


    void ResetLine();//used after a column was inced
    void IncrementLine();
    void IncrementColumn();

    Token Tokenify(gstd::String string);
public:
    Syntax Lex(const std::vector<SFON::Unit>& units){
        Syntax syntax;
        syntax += Header_Syntax;
        syntax += Token(EOL);

        for (const SFON::Unit& child : units){

            const std::optional<Types>& typeData = Registry::GetTypeData(child.GetDataType());

            if(typeData == std::nullopt)
                throw std::runtime_error("Type Mismatch");


            syntax += Declaration_Syntax.EmplaceValues({child.GetName(), typeData->typeName});

            if(typeData->clssficatn == container){
                syntax += Container_Syntax.EmplaceValues({child.GetIf<std::vector<SFON::Unit>>()});
                
            }

            syntax += Scalar_Syntax.EmplaceValues({child.GetString()});
        }
    }
    //Take any input -- throw if error + error line + column
    void Lex(const std::ifstream& file);
};