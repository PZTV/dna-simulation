#ifndef CHROMOSOME_HPP
#define CHROMOSOME_HPP

#include "DoublyLinkedList.hpp"

class Chromosome{
  public:
    Chromosome *next;
    Chromosome *prev;
    DoublyLinkedList genes;
    Chromosome(const DoublyLinkedList &,Chromosome *,Chromosome *);
};

#endif