/**
* DoublyLinkedList.cpp
* Bagli liste yapisinin kaynak dosyasi.
* Veri Yapilari 2. Ogretim A grubu
* Veri Yapilari 1. odev
* 13.11.2024
* Ömer Akkıyal omer.akkiyal@ogr.sakarya.edu.tr
*/
#include "../include/DoublyLinkedList.hpp"
    Node * DoublyLinkedList::findPrevByPosition(int index){
      if(index<0 || index>length) throw "Index out of range";
      return findExactByPosition(index-1);
    }
    Node * DoublyLinkedList::findExactByPosition(int index){
      if(isEmpty()) throw "List is empty";
      if(index<0 || index>=length) throw "Index out of range";
      return findExactByPositionRecursive(index,head,mid,last,length);
    }
    Node* DoublyLinkedList::findExactByPositionRecursive(int index,Node* startNode,Node* midNode, Node *lastNode, int size){
      if(index==0) return startNode;
      else if(index==size/2) return midNode;
      else if (index==size-1) return lastNode;

      if(index>size/2){
        startNode = midNode->next;
        int rightCount = size - (size/2) - 1;
        int moveCount = (rightCount/2) + 1; 
        for(int i=0; i<moveCount; i++){
          midNode = midNode->next;
        }
        int leftCount = size - rightCount;
        index = index - leftCount;
        size = rightCount;
        return findExactByPositionRecursive(index,startNode,midNode,lastNode,size);
      }
      else{
        lastNode = midNode->prev;
        int rightCount = size-(size/2);
        int leftCount = size - rightCount;
        int moveCount;
        if(leftCount%2 == 0) moveCount = leftCount/2;
        else moveCount = (leftCount/2)+1;
        for(int i=0;i<moveCount;i++){
          midNode = midNode->prev;
        }
        size = leftCount;
        return findExactByPositionRecursive(index,startNode,midNode,lastNode,size);
      }
    }

    DoublyLinkedList::DoublyLinkedList(){
      head=NULL;
      mid=NULL;
      last=NULL;
    }
    DoublyLinkedList::DoublyLinkedList(const DoublyLinkedList& other) {
      head = mid = last = NULL;
      length = 0;
      for (Node* p = other.head; p != NULL; p = p->next) {
          add(p->data);
      }
    }
    int DoublyLinkedList::size(){
      return length;
    }
    bool DoublyLinkedList::isEmpty() const{
      return length==0;
    }
    const char& DoublyLinkedList::getFirst(){
      if(isEmpty()) throw "List is empty";
      return head->data;
    } 
    const char& DoublyLinkedList::getMid(){
      if(isEmpty()) throw "List is empty";
      return mid->data;
    }
    const char& DoublyLinkedList::getLast(){
      if(isEmpty()) throw "List is empty";
      return last->data;
    }
    int DoublyLinkedList::indexOf(const char& item){
      int index = 0;
      for(Node *itr=head; itr!= NULL; itr=itr->next ){
        if(itr->data == item) return index;
        index++;
      }
      throw "Item not found";
    }
    char DoublyLinkedList::elementAt(int index){
      return findExactByPosition(index)->data;
    }


    bool DoublyLinkedList::find(const char& item){
      for(Node *itr=head; itr!=NULL; itr=itr->next){
        if(itr->data == item) return true;
      }
      return false;
    }
    void DoublyLinkedList::add(const char& item){
      insert(length,item);
    }
    void DoublyLinkedList::insert(int index, const char &item){
      if(index<0||index>length) throw "Index out range";
      if(index == 0){
        head = new Node(item,head,NULL);
        if(head->next!=NULL) head->next->prev = head;
      }
      else{
        Node *p = findPrevByPosition(index);
        p->next = new Node(item,p->next,p);
        if(p->next->next!=NULL) p->next->next->prev = p->next;
      }
      length++;
      if(length==1) mid=last=head;
      else{
        if(length%2==0 && index>=length/2) mid = mid->next; 
        else if(length%2==1 && index<=length/2) mid = mid->prev;
        if(index==length-1) last = last->next;
      }

    }
    void DoublyLinkedList::remove(const char&item){
      int index = indexOf(item);
      removeAt(index);
    }
    void DoublyLinkedList::removeAt(int index){
      if(index<0 || index>=length) throw "Index out of range";
      if(isEmpty()) throw "List is empty";
      Node *r;
      if(index==0){
       r = head;
       if(head!=NULL && length!=1) r->next->prev = NULL; 
       head = r->next;
      }
      else{
        Node *p = findPrevByPosition(index);
        r = p->next;
        p->next = r->next;
        if(r->next!=NULL) r->next->prev = p;
      }
      length--;
      if(isEmpty()){
        mid = last = head = NULL;
      }
      else if(length==1) mid = last = head;
      else{
        if (length % 2 == 0 && index <= length / 2) mid = mid->next;
        else if (length % 2 == 1 && index >= length / 2) mid = mid->prev;


        if (index == length) last = last->prev;
      }
      delete r;
    }
    void DoublyLinkedList::updateAt(int index,const char &item='X'){
      if(isEmpty()) throw "List is empty";
      if(index<0 || index>=length) throw "Index out of range";
      findExactByPosition(index)->data = item;
    }

    DoublyLinkedList DoublyLinkedList::getFirstHalf(){
      if(isEmpty()) throw "List is empty";
      DoublyLinkedList firstHalf;
      Node *p = head;
      while(p!=mid){
        firstHalf.add(p->data);
        p=p->next;
      }
      if(firstHalf.isEmpty()) firstHalf.add(head->data);
      return firstHalf;
    }
    DoublyLinkedList DoublyLinkedList::getSecondHalf(){
      if(isEmpty()) throw "List is empty";
      DoublyLinkedList secondHalf;
      Node *p = (length%2 == 0) ? mid:mid->next;
      while(p != NULL){
        secondHalf.add(p->data);
        p = p->next;
      }
      if(secondHalf.isEmpty()) secondHalf.add(head->data);
      return secondHalf;
    }
    ostream& operator<<(ostream& ekran, const DoublyLinkedList& r){
      if(r.isEmpty()) ekran << "List is empty";
      else{
        for(Node *itr=r.head;itr!=NULL;itr=itr->next){
          if(itr->next==NULL) ekran<<itr->data;
          else ekran<<itr->data<<" ";
        }
      }
      return ekran;
    }
    DoublyLinkedList& DoublyLinkedList::operator=(const DoublyLinkedList& other) {
      if (this != &other) {
          clear();
          for (Node* p = other.head; p != NULL; p = p->next) {
              add(p->data);
          }
      }
      return *this;
    }
    bool DoublyLinkedList::operator==(DoublyLinkedList other) {
      return this!=&other ? false:true;
    }
    DoublyLinkedList DoublyLinkedList::operator+(DoublyLinkedList &other) const{
      DoublyLinkedList result = *this;
      for (int i = 0; i < other.size(); ++i) {
        result.add(other.elementAt(i));
      }
      return result;
    }
    void DoublyLinkedList::clear(){
      while(!isEmpty()){
        removeAt(0);
      }
      head = mid = last = NULL;
    }
    char DoublyLinkedList::smallest(){
      if(this->isEmpty()) throw "List is empty";
      char e = this->getLast();
      Node *p = this->last;
      for(int i=length-1; i>=0;i--){
        if(p->data < e){
          e = p->data; 
          return e;
        } 
        p=p->prev;
      }
      return e;
    }
    DoublyLinkedList::~DoublyLinkedList(){
      clear();
    }