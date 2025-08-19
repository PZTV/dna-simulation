#ifndef DOUBLYLINKEDLIST_HPP
#define DOUBLYLINKEDLIST_HPP
#include "Node.hpp"

class DoublyLinkedList{
  private:
    Node *head;
    Node *mid;
    Node *last;
    int length = 0;

    Node *findPrevByPosition(int);
    Node *findExactByPosition(int);
    Node *findExactByPositionRecursive(int ,Node* ,Node* , Node *, int );

  public:
    DoublyLinkedList();
    DoublyLinkedList(const DoublyLinkedList& );
    int size();
    bool isEmpty() const;
    const char& getFirst();
    const char& getMid();
    const char& getLast();
    int indexOf(const char& );
    char elementAt(int );

    bool find(const char& );
    void add(const char& );
    void insert(int , const char &);
    void remove(const char&);
    void removeAt(int );
    void updateAt(int,const char &);

    DoublyLinkedList getFirstHalf();
    DoublyLinkedList getSecondHalf();
    friend ostream& operator<<(ostream& , const DoublyLinkedList& );
    DoublyLinkedList& operator=(const DoublyLinkedList& );
    bool operator==(DoublyLinkedList );
    DoublyLinkedList operator+(DoublyLinkedList &) const;
    void clear();
    char smallest();
    ~DoublyLinkedList();
};

#endif