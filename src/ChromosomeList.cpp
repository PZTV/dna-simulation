/**
* ChromosomeList.cpp
* ChromosomeList adli kromozom turunde veri tutan liste yapisinin kaynak kodlari.
* Veri Yapilari 2. Ogretim A grubu
* Veri Yapilari 1. odev
* 15.11.2024
* Ömer Akkıyal omer.akkiyal@ogr.sakarya.edu.tr
*/

#include "../include/ChromosomeList.hpp"
    Chromosome* ChromosomeList::findPrevByPosition(int index){
      if(index<0 || index>length) throw "Index out of range";
      return findExactByPosition(index-1);
    }
    Chromosome* ChromosomeList::findExactByPosition(int index){
      if(isEmpty()) throw "List is empty";
      if(index<0 || index>=length) throw "Index out of range";
      return findExactByPositionRecursive(index,head,mid,last,length);
    }
    Chromosome* ChromosomeList::findExactByPositionRecursive(int index,Chromosome* startChromosome,Chromosome* midChromosome, Chromosome *lastChromosome, int size){
      if(index==0) return startChromosome;
      else if(index==size/2) return midChromosome;
      else if (index==size-1) return lastChromosome;

      if(index>size/2){
        startChromosome = midChromosome->next;
        int rightCount = size - (size/2) - 1;
        int moveCount = (rightCount/2) + 1; 
        for(int i=0; i<moveCount; i++){
          midChromosome = midChromosome->next;
        }
        int leftCount = size - rightCount;
        index = index - leftCount;
        size = rightCount;
        return findExactByPositionRecursive(index,startChromosome,midChromosome,lastChromosome,size);
      }
      else{
        lastChromosome = midChromosome->prev;
        int rightCount = size-(size/2);
        int leftCount = size - rightCount;
        int moveCount;
        if(leftCount%2 == 0) moveCount = leftCount/2;
        else moveCount = (leftCount/2)+1;
        for(int i=0;i<moveCount;i++){
          midChromosome = midChromosome->prev;
        }
        size = leftCount;
        return findExactByPositionRecursive(index,startChromosome,midChromosome,lastChromosome,size);
      }
    }
    void ChromosomeList::loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
          throw "File error";
        }

        string line;
        while (std::getline(file, line)) {
            DoublyLinkedList geneList;
            stringstream ss(line);
            string gene;

            while (getline(ss, gene, ' ')) {
                for (char ch : gene) {
                    geneList.add(ch);
                }
            }
            add(geneList);
        }

        file.close();
        cout << "Kromozomlar " << filename << " dosyasindan basariyla yuklendi.\n";
    }

    void ChromosomeList::addToFile(const string& filename, DoublyLinkedList& genes){
      ofstream file(filename,ios::app);
      if(!file.is_open()){
        throw "File.error";
      }
      file<<endl;
      file<<genes;
      file.close();
    }
    void ChromosomeList::addToFile(const string& filename, DoublyLinkedList& genes1,DoublyLinkedList& genes2){
      ofstream file(filename,ios::app);
      if(!file.is_open()){
        throw "File error";
      }
      file<<endl;
      file<<genes1;
      file<<endl;
      file<<genes2;
      file.close();
    }
    void ChromosomeList::lineUpdate(const string& filename, int lineIndex, DoublyLinkedList& genes) {
        ifstream file(filename);
        if (!file.is_open()) {
          throw "File error";
        }

        ofstream tempFile("temp.txt");
        if (!tempFile.is_open()) {
          throw "File error";
        }

        string line;
        int currentIndex = 0;
        bool lineUpdated = false;

        while (getline(file, line)) {
          if (currentIndex == lineIndex) {

              tempFile << genes;
              lineUpdated = true;
          } else {

              tempFile << line;
          }
          if(currentIndex!=length-1)tempFile << '\n'; 
          currentIndex++;
        }
        file.close();
        tempFile.close();

        if (lineUpdated) {
            std::remove(filename.c_str());            
            rename("temp.txt", filename.c_str());
        } else {
            std::remove("temp.txt"); 
            throw "Line index out of range";
        }
    }



    ChromosomeList::ChromosomeList(){
      head=NULL;
      mid=NULL;
      last=NULL;
    }
    ChromosomeList::ChromosomeList(const string& filename) {
      head=NULL;
      mid=NULL;
      last=NULL;
      loadFromFile(filename);
    }
    int ChromosomeList::size(){
      return length;
    }
    bool ChromosomeList::isEmpty() const{
      return length==0;
    }
    const DoublyLinkedList& ChromosomeList::getFirst(){
      if(isEmpty()) throw "List is empty";
      return head->genes;
    } 
    const DoublyLinkedList& ChromosomeList::getMid(){
      if(isEmpty()) throw "List is empty";
      return mid->genes;
    }
    const DoublyLinkedList& ChromosomeList::getLast(){
      if(isEmpty()) throw "List is empty";
      return last->genes;
    }
    int ChromosomeList::indexOf(const DoublyLinkedList& item){
      int index = 0;
      for(Chromosome *itr=head; itr!= NULL; itr=itr->next ){
        if(itr->genes == item) return index;
        index++;
      }
      throw "Item not found";
    }
    DoublyLinkedList ChromosomeList::elementAt(int index) {
      return findExactByPosition(index)->genes;
    }
    void ChromosomeList::add(const DoublyLinkedList& item){
      insert(length,item);
    }
    void ChromosomeList::insert(int index, const DoublyLinkedList &item){
      if(index<0||index>length) throw "Index out range";
      if(index == 0){
        head = new Chromosome(item,head,NULL);
        if(head->next!=NULL) head->next->prev = head;
      }
      else{
        Chromosome *p = findPrevByPosition(index);
        p->next = new Chromosome(item,p->next,p);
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
    void ChromosomeList::remove(const DoublyLinkedList&item){
      int index = indexOf(item);
      removeAt(index);
    }
    void ChromosomeList::removeAt(int index){
      if(index<0 || index>=length) throw "Index out of range";
      if(isEmpty()) throw "List is empty";
      Chromosome *r;
      if(index==0){
       r = head;
       if(head!=NULL && length!=1) r->next->prev = NULL; 
       head = r->next;
      }
      else{
        Chromosome *p = findPrevByPosition(index);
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
      r->genes.clear();
      delete r;
    }
    void ChromosomeList::crossOver(int index1,int index2, const string& filename){
      if(index1<0 || index1>=length || index2<0 || index2>=length) throw "Index out of range";
      DoublyLinkedList genes1=this->elementAt(index1),genes2=this->elementAt(index2);
      DoublyLinkedList genes1FirstHalf = genes1.getFirstHalf();
      DoublyLinkedList genes2SecondHalf = genes2.getSecondHalf();
      DoublyLinkedList newGenes1 = genes1FirstHalf + genes2SecondHalf;
      this->add(newGenes1);
      DoublyLinkedList genes1SecondHalf = genes1.getSecondHalf();
      DoublyLinkedList genes2FirstHalf = genes2.getFirstHalf();
      DoublyLinkedList newGenes2 = genes1SecondHalf + genes2FirstHalf;
      this->add(newGenes2);
      // addToFile("Dna.txt",newGenes1,newGenes2);
    }
    void ChromosomeList::mutate(int indexOfChromosome, int indexOfGen){
      if(indexOfChromosome<0 || indexOfChromosome>=length) throw "Index out of range";
      Chromosome *mutateChromosome = findExactByPosition(indexOfChromosome);
      if(indexOfGen<0 || indexOfGen>=mutateChromosome->genes.size()) throw "Index out of range";
      mutateChromosome->genes.updateAt(indexOfGen,'X');
      // lineUpdate("Dna.txt",indexOfChromosome,mutateChromosome->genes);
    }
    void ChromosomeList::clear(){
      while(!isEmpty()){
        removeAt(0);
      }
      head = mid = last = NULL;
    }
    void ChromosomeList::displayAll(){
      if(isEmpty()) throw "List is empty";
      Chromosome *p = head;
      for(int i = 0; i<length; i++){
        cout<<p->genes<<endl;
        p=p->next;
      }
    }
    void ChromosomeList::display(){
      if(isEmpty()) throw "List is empty";
      Chromosome *p= this->head;
      for(int i=0;i<length;i++){
        cout<<p->genes.smallest()<<" ";
        p = p->next;
      }
      cout<<endl;
    }
    ChromosomeList::~ChromosomeList(){
      clear();
    }
    