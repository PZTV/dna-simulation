/**
* Node.cpp
* Bagli liste dugum yapisinin kaynak dosyasi.
* Veri Yapilari 2. Ogretim A grubu
* Veri Yapilari 1. odev
* 13.11.2024
* Ömer Akkıyal omer.akkiyal@ogr.sakarya.edu.tr
*/
#include "../include/Node.hpp"

Node::Node(const char &data,Node *next=NULL,Node *prev=NULL){
    this->next = next;
    this->prev = prev;
    this->data = data;
}