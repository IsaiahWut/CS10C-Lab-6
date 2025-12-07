#include <iostream>
#include <sstream>
#include <stack>

#include "arithmeticExpression.h"

using namespace std;

// Constructor
arithmeticExpression::arithmeticExpression(const string& expression)
  : infixExpression(expression),
    root(nullptr)
{
}

// Destructor
arithmeticExpression::~arithmeticExpression(){
    // left and right are deleted in the treeNode struct
    delete root;
}

/* Converts the infixExpression to its equivalent postfix string
     and then generates the tree and assigns the root node to the 
     root data field. The key for the first node is 'a', 'b' for the second node and so on. */
void arithmeticExpression::buildTree(){
    stack<TreeNode*> treeStack;
    string postfixExpression = infix_to_postfix();

    for(unsigned i = 0; i < postfixExpression.size(); i++){
        TreeNode* newNode = new TreeNode((postfixExpression.at(i)), 'a' + i); 

        if(priority(postfixExpression.at(i) == 0)){
            treeStack.push(newNode);
        }
        // if we find that we have an operation
        // we will pop the last two off the stack
        else if(priority(postfixExpression.at(i)) > 0){
            newNode->right = treeStack.top();
            treeStack.pop();
            newNode->left = treeStack.top();
            treeStack.pop();
            treeStack.push(newNode);
            root = newNode;
        }
        else{
            // if it is a regular letter, just push it onto the stack
            treeStack.push(newNode);
        }
    }
}

void arithmeticExpression::infix() const{
    infix(root);
}

void arithmeticExpression::prefix() const{
    prefix(root);
}

void arithmeticExpression::postfix() const{
    postfix(root);
}


int arithmeticExpression::priority(char op) {
    int priority = 0;
    if (op == '(') {
        priority =  3;
    }
    else if (op == '*' || op == '/') {
        priority = 2;
    }
    else if (op == '+' || op == '-') {
        priority = 1;
    }
    return priority;
}

string arithmeticExpression::infix_to_postfix() const {
    stack<char> s;
    ostringstream oss;
    char c;
    for(unsigned i = 0; i< infixExpression.size();++i) {
        c = infixExpression.at(i);
        if (c == ' ') {
            continue;
        }
        if (c == '+' || c == '-' || c == '*' || c == '/' || c == '(' || c == ')') { //c is an operator
            if ( c == '(') {
                s.push(c);
            }
            else if (c == ')') {
                while(s.top() != '(') {
                    oss << s.top();
                    s.pop();
                }
                s.pop();
            }
            else{
                while(!s.empty() && priority(c) <= priority(s.top())) {
                    if (s.top() == '(') {
                        break;
                    }
                    oss << s.top();
                    s.pop();
                }
                s.push(c);
            }
        }
        else{ //c is an operand
            oss << c;
        }
    }
    while(!s.empty()) {
        oss << s.top();
        s.pop();
    }
    return oss.str();
}


/* Helper function that outputs the infix notation of the arithmetic expression tree
     by performing the inorder traversal of the tree.
     An opening and closing parenthesis must be added at the 
     beginning and ending of each expression. */
   // (2 + 3) a operator b
  void arithmeticExpression::infix(TreeNode* subtree) const{
    if(subtree != nullptr){
        // if the node is not an operand
        if(priority(subtree->data) == 0){
            cout << subtree->data;
        }
        else{
            // add the parentheses
            cout << "(";
            infix(subtree->left);
            cout << subtree->data;
            infix(subtree->right);
            cout << ")";
        }
    }
  }

  /* Helper function that outputs the prefix notation of the arithmetic expression tree
     by performing the preorder traversal of the tree. */
     // (+ 2 3) operator a b
  void arithmeticExpression::prefix(TreeNode* subtree) const{
    if(subtree != nullptr){
        cout << subtree->data;
        prefix(subtree->left);
        prefix(subtree->right);

    }
  }

  /* Helper function that outputs the postfix notation of the arithmetic expression tree
     by performing the postorder traversal of the tree. */
   // (a b + ) a b operator
  void arithmeticExpression::postfix(TreeNode* subtree) const{
    if(subtree != nullptr){
        postfix(subtree->left);
        postfix(subtree->right);
        cout << subtree->data;
    }
  }