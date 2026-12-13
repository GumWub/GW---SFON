#include "modules/lexer.h"


//USE the lexer to create your Syntax rules and syntax


//concrete syntax elements
terminal CONTAINER_START = '{';
terminal CONTAINER_END = '}';

terminal VALUE_START = '[';
terminal VALUE_END = ']';

terminal SEPARATOR = ',';
terminal EQUAL = '=';

terminal FW_SLASH = '/';
terminal STAR = '*';


//these are used to give your document a shape
terminal EOL = '\n';
terminal INDENT = '\t';
terminal SPACE = ' ';

//need values at runtime
//Will use these as identifiers
value variable_type = 't';//the registry handles the types, this is just a mental model too
value variable_name = 'n';
value variable_content = 'v';
value container_content = 'c';
value id_value = 'g';

//abstract notations
non_terminal container = 'C';//Arbitrary container, this is simply a mental model
non_terminal scalar = 'S';//Arbitrary variable, this is simply a mental model
non_terminal header = 'h';//derived from the SFON_Header
non_terminal id = 'i';
non_terminal declaration = 'd';

optionals t[4] = {EOL, INDENT, SPACE, comment};//Skip these during the tokenization process (while outside of a scope)


//kinda rules -- Excuse me for the weird syntax
/* GLOBAL */ Grammar_Rule Document_Rule = Grammar_Rule(header, Header_Syntax, 1) & Grammar_Rule(id, ID_Syntax, 1) & Container_Content_Rule;


Grammar_Rule Declaration_Rule = Grammar_Rule(declaration, Declaration_Syntax, 1);
Grammar_Rule Container_Rule = Grammar_Rule(container, Container_Syntax, 1);
Grammar_Rule Container_Content_Rule = Grammar_Rule( (Line_Rule), MANY );
Grammar_Rule Variable_Rule = Grammar_Rule(scalar, Scalar_Syntax, 1);
Grammar_Rule Line_Rule = Declaration_Rule & Grammar_Rule((Variable_Rule | Container_Rule), 1);
Grammar_Rule Comments_Rule = Grammar_Rule(comment, Comment_Syntax, 1);//Comments are handled internally -- Just pick a syntax


//Kinda syntax -- While Serializing//while parsing -> match syntax with expected grammar rule
Syntax Comment_Syntax = Token(FW_SLASH) + Token(STAR) + Token(comment) + Token(STAR) + Token(FW_SLASH);
Syntax Header_Syntax = Token(VALUE_START) + Token(PROGRAM_NAME)+ Token(SEPARATOR) + Token(VERR_Name) + Token(SEPARATOR) + Token(gstd::String::ToString(VERR)) + Token(VALUE_END);
Syntax ID_Syntax = Token(VALUE_START) + Token(id_value) + Token(VALUE_END);
Syntax Declaration_Syntax = Token(VALUE_START) + Token(variable_name) + Token(SEPARATOR) + Token(variable_type) + Token(VALUE_END);
Syntax Scalar_Syntax =  Token(EQUAL) + Token(VALUE_START) + Token(variable_content) + Token(VALUE_END);
Syntax Container_Syntax = Token(CONTAINER_START) + Token(container_content) + Token(CONTAINER_END);