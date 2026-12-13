#pragma once

#include <any>
#include <fstream>
#include <iostream>
#include <variant>
#include <vector>

#include "SFON Header.h"
#include "registry.h"
#include "dom.h"

//Tokens

using terminal = char;
using non_terminal = char;
using alternative = char;

terminal CONTAINER_START = '{';
terminal CONTAINER_END = '}';

terminal VALUE_START = '[';
terminal VALUE_END = ']';

terminal SEPARATOR = ',';
terminal EQUAL = '=';

terminal EOL = '\n';
terminal INDENT = '\t';

non_terminal variable_type = 't';//the registry handles the types, this is just a mental model too
non_terminal variable_name = 'n';
non_terminal container = 'C';////Arbitrary container, this is simply a mental model
non_terminal scalar = 'S';//Arbitrary variable, this is simply a mental model
non_terminal header = 'h';//derived from the SFON_Header

non_terminal id = 'i';//Decided by user -- helps id their doc

Token OR = Token('|', 1);
Token AND = Token('&', 1);


//kinda rules
Grammar Container_Rule = Token(container) + OR + Token(scalar);
Grammar Variable_Rule = Token(scalar, 1);
Grammar Document_Rule = Token(header, 1) + AND + Token(id, 1)+ AND + Container_Rule;


//Kinda syntax
Grammar Document_Syntax = Token(INDENT) + Token(CONTAINER_START) + Container_Rule + Token(INDENT) + Token(CONTAINER_END);
Grammar ID_Syntax = Token(INDENT) + Token(VALUE_START, 1) + Token(id, 1) + Token(VALUE_END, 1) + Token(EOL);
Grammar Header_Syntax = Token(INDENT) + Token(VALUE_START, 1) + Token(PROGRAM_NAME, 1)+ Token(SEPARATOR, 1) + Token(VERR_Name, 1) + Token(SEPARATOR, 1) + Token(VERR, 1) + Token(VALUE_END, 1) + Token(EOL);
Grammar Variable_Syntax = Token(INDENT) + Token(VALUE_START, 1) + Token(variable_name, 1) + Token(variable_type, 1) + Token(SEPARATOR, 1) + Token(variable_type, 1) + Token(VALUE_END, 1) + Token(EQUAL, 1) + Token(VALUE_START, 1) + Variable_Rule + Token(VALUE_END, 1) + Token(EOL);
Grammar Container_Syntax = Token(INDENT) + Token(VALUE_START, 1) + Token(variable_name, 1) + Token(variable_type, 1) + Token(SEPARATOR, 1) + Token(variable_type, 1) + Token(VALUE_END, 1) + Token(EOL,1)+ Token(INDENT) + Token(CONTAINER_START, 1) + Container_Rule + Token(CONTAINER_END, 1) + Token(INDENT) + Token(EOL);


class Token{
    std::variant<terminal, non_terminal, Grammar> token_types;
    bool isLiteral;//js print it directly During Serialization || Get rid of it during parsing => string and terminal are literals
    size_t m_quantity;

public:
    bool IsLiteral() const;
    char GetChar() const;
    size_t GetQuantity() const;

    //quantity is self explanatory, those who don't have a quantity means that they're optional/can have n instances (it's up to the user)
    Token(terminal token, size_t quantity);
    Token(non_terminal token, size_t quantity);
    Token(Grammar rule, size_t quantity);
    Token(gstd::String str, size_t quantity);
    Token(Grammar rule);
    Token(terminal token);
    Token(non_terminal token);
    Token(gstd::String str);
};

class Grammar{
    std::vector<Token> grammar_rule;
    size_t m_index;

    void ResetIndex();
    void IncrementIndex();
public:
    //returns the current token and increments the index;
    const Token& GetToken() const;
    void ResetIndex();

    //Grammar rule cannot have 1 token only
    Grammar& operator+=(const Token& other);
    Grammar& operator+(const Token& other);

    Grammar& operator=(const Grammar& other);

    Grammar();
    Grammar(const Token& token);
    Grammar(const Grammar& rule);
};

Grammar& operator+(const Token& lhs, const Token& rhs);
Grammar& operator+(const Token& lhs, Grammar& rhs);

class Lexer{
    
    Grammar gr;

    size_t line;
    size_t column;


    void ResetLine();//used after a column was inced
    void IncrementLine();
    void IncrementColumn();

    Token Tokenify(gstd::String string);
public:

    //Take any input -- throw if error + error line + column
    Grammar Lex(const SFON::Dom& dom);
    Grammar Lex(const std::ifstream& file);
};