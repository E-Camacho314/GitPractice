//--------------------------------------------------------------
// Predictive Recursive Descent Parser with AST Creation
// S → E
// E → TE’
// E'→ +TE’ | -TE’ | ε 
// T → (E) | num
//--------------------------------------------------------------

#include <iostream>
#include <string>

using namespace std;

//---- Token types
enum TokenType 
{
    TOK_LPAREN, TOK_RPAREN, TOK_PLUS, TOK_MINUS, TOK_NUM, TOK_END, TOK_INVALID
};

//---- Token structure
struct Token 
{
    TokenType type;
    char value;
};



//--------------------------------------------------------------
// AST struct and cheap ctor
//--------------------------------------------------------------
struct AST 
{
    TokenType tok;
    char terminal; 
    AST* left;
    AST* right;
};

AST* make_AST(TokenType tok, char value) 
{ 
    AST* tree = new AST;
    tree->tok = tok; 
    tree->terminal = value; 
    tree->left = NULL; 
    tree->right = NULL; 
    return tree;
}


//--------------------------------------------------------------
// Lexer class to tokenize the input
//--------------------------------------------------------------
class Lexer 
{
public:
    Lexer(const string& input) : input(input), index(0) {}

    Token getToken() 
    {
        // Skip whitespace
        while (index < input.length() && isspace(input[index]))
            index++;

        if (index >= input.length())
            return {TOK_END, '\0'};

        char currentChar = input[index++];
        
        switch (currentChar) 
        {
            case '(': return {TOK_LPAREN, '('};
            case ')': return {TOK_RPAREN, ')'};
            case '+': return {TOK_PLUS, '+'};
            case '-': return {TOK_MINUS, '-'};
            case '0' ... '9': return {TOK_NUM, currentChar};
            default: return {TOK_INVALID, currentChar};
        }
    }

private:
    string input;
    int index;
};



//--------------------------------------------------------------
// Recursive Descent Parser class
//--------------------------------------------------------------
class Parser 
{
public:
    Parser(Lexer& lexer) : lexer(lexer), currentToken(lexer.getToken()) {}
    AST* parseS();
private:
    void match(TokenType expectedType);
    AST* parseE();
    AST* parseEP();
    AST* parseT();

    Lexer& lexer;
    Token currentToken;
};

//--------------------------------------------------------------
// match consumes a token if it matches the expected type
//--------------------------------------------------------------
void Parser::match(TokenType expectedType) 
{
    if (currentToken.type == expectedType)
    {
        cout << "consume: " << currentToken.value << endl;
        currentToken = lexer.getToken();
    }
    else 
    {
        cerr << "Syntax Error: Expected token of type " << expectedType << ", but got " << currentToken.type << endl;
        exit(1);
    }
}


//--------------------------------------------------------------
// S -> E
//--------------------------------------------------------------
AST* Parser::parseS() 
{
    cout << "parseS" << endl;

    return parseE();
}

//--------------------------------------------------------------
// E -> TE'
//--------------------------------------------------------------
AST* Parser::parseE() 
{
    cout << "parseE" << endl;

    AST* tree_T = parseT();
    AST* tree_EP = parseEP();
    tree_EP->left = tree_T;
    return tree_EP;
}

//--------------------------------------------------------------
// E'→ +TE’ | -TE’ | ε
//--------------------------------------------------------------
AST* Parser::parseEP() 
{
    cout << "parseEP" << endl;

    if (currentToken.type == TOK_PLUS) 
    {
        char value = currentToken.value;
        match(TOK_PLUS);      //---- consume '+'
        AST* tree_PLUS = make_AST(TOK_PLUS, value);
        AST* tree_T = parseT();
        AST* tree_EP = parseEP();
        if (tree_EP != NULL)    
            tree_EP->left = tree_T;
        else
            tree_EP = tree_T;
        tree_PLUS->right = tree_EP;
        return tree_PLUS;
    } 
    else if (currentToken.type == TOK_MINUS) 
    {
        char value = currentToken.value;
        match(TOK_MINUS);      //---- consume '-'
        AST* tree_MINUS = make_AST(TOK_MINUS, value);
        AST* tree_T = parseT();
        AST* tree_EP = parseEP();    
        if (tree_EP != NULL)    
            tree_EP->left = tree_T;
        else
            tree_EP = tree_T;
        tree_MINUS->right = tree_EP;
        return tree_MINUS;
    }
    else
        return NULL;
}



//--------------------------------------------------------------
// T → (E) | num
//--------------------------------------------------------------
AST* Parser::parseT() 
{
    cout << "parseT" << endl;

    if (currentToken.type == TOK_LPAREN) 
    {
        match(TOK_LPAREN);      //---- consume '('
        AST* tree_E = parseE();
        if (currentToken.type == TOK_RPAREN) 
        {
            match(TOK_RPAREN);  //---- consume ')'
            return tree_E;
        }

        return NULL;    
    } 
    else if (currentToken.type == TOK_NUM) 
    {
        char value = currentToken.value;
        match(TOK_NUM);      //---- consume '0...9'
        return make_AST(TOK_NUM, value);    
    }
    else
        return NULL;
}


//--------------------------------------------------------------
// PrintTree
//--------------------------------------------------------------
void PrintTree(AST* tree, int level = 0)
{
    if (!tree) return;

    // Print left subtree
    PrintTree(tree->left, level + 1);

    // Print current node
    for (int i = 0; i < level; ++i)
        cout << "  ";
   
    cout << tree->terminal << endl;

    // Print right subtree
    PrintTree(tree->right, level + 1);
}


//--------------------------------------------------------------
// main
//--------------------------------------------------------------
int main() 
{
    string input;
    cout << "Enter input string: ";
    getline(cin, input);

    Lexer lexer(input);
    Parser parser(lexer);

    AST* tree_S = NULL;
    tree_S = parser.parseS();
    PrintTree(tree_S);
    cout << "Done";
    cout << "Completed TREEEEEEEEEEEE" << endl;

    return 0;
}



