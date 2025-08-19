#ifndef CHROMOSOMELIST_HPP
#define CHROMOSOMELIST_HPP

#include <fstream>
#include <sstream>
#include <string>
#include "Chromosome.hpp"

class ChromosomeList{
  private:
    Chromosome *head;
    Chromosome *mid;
    Chromosome *last;
    int length = 0;
    
    Chromosome *findPrevByPosition(int );
    Chromosome *findExactByPosition(int );
    Chromosome *findExactByPositionRecursive(int ,Chromosome* ,Chromosome* , Chromosome *, int );
    void loadFromFile(const string& );
    void addToFile(const string& , DoublyLinkedList& );
    void addToFile(const string& , DoublyLinkedList& ,DoublyLinkedList &);
    void lineUpdate(const string& , int , DoublyLinkedList& );

  public:
    ChromosomeList();
    ChromosomeList(const string& );
    int size();
    bool isEmpty() const;
    const DoublyLinkedList& getFirst();
    const DoublyLinkedList& getMid();
    const DoublyLinkedList& getLast();
    int indexOf(const DoublyLinkedList& );
    DoublyLinkedList elementAt(int );
    void add(const DoublyLinkedList& );
    void insert(int , const DoublyLinkedList &);
    void remove(const DoublyLinkedList&);
    void removeAt(int );
    void crossOver(int ,int , const string& );
    void mutate(int , int );
    void clear();
    void displayAll();
    void display();
    ~ChromosomeList();

};


#endif