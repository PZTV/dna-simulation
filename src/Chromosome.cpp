/**
* Chromosome.cpp
* ChromosomeList liste yapisinin Chromosome isimli dugum yapisinşin kaynak dosyasi.
* Veri Yapilari 2. Ogretim A grubu
* Veri Yapilari 1. odev
* 15.11.2024
* Ömer Akkıyal omer.akkiyal@ogr.sakarya.edu.tr
*/

#include "../include/Chromosome.hpp"

Chromosome::Chromosome(const DoublyLinkedList &genes,Chromosome *next = NULL,Chromosome *prev = NULL){
  this->next = next;
  this->prev = prev;
  this->genes = genes;
}
