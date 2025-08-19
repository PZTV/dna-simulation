#ifndef NODE_HPP
#define NODE_HPP

#include <iostream>
using namespace std;
class Node{
  public:
    Node *next;
    Node *prev;
    char data;
    Node(const char &,Node *,Node *);
};

#endif