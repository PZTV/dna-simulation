/**
* Test.cpp
* Programin main dosyasi.
* Veri Yapilari 2. Ogretim A grubu
* Veri Yapilari 1. odev
* 17.11.2024
* Ömer Akkıyal omer.akkiyal@ogr.sakarya.edu.tr
*/

#include <iostream>
#include <string>
#include <chrono>
#include "../include/ChromosomeList.hpp" 
using namespace chrono;

void automaticOperations(ChromosomeList *Dna) {
  std::ifstream inputFile("Operations.txt");
  if (!inputFile) {
      throw "File error";
  }

  string line;
  while (getline(inputFile, line)) {
      istringstream iss(line); 
      char operationType;
      int value1, value2;
      if (!(iss >> operationType >> value1 >> value2)) {
          throw "Invalid operation format";
      }    
      if (operationType == 'C') {
          Dna->crossOver(value1,value2,"Dna.txt");
      } else if (operationType == 'M') {
          Dna->mutate(value1,value2);
      } else {
          throw "Invalid operation format";
      }
  }
  inputFile.close();
}
int main(){
  ChromosomeList *Dna = new ChromosomeList("Dna.txt");
  int chr1Index, chr2Index;
  int chrIndex, genIndex;
  int choice = 0;
  do{
    system("CLS");
    cout<<"1- Caprazlama"<<endl;
    cout<<"2- Mutasyon"<<endl;
    cout<<"3- Otomatik Islemler"<<endl;
    cout<<"4- Ekrana Yaz"<<endl;
    cout<<"5- Cikis"<<endl;
    cout<<"Yapmak istediginiz islemi giriniz: ";
    cin>>choice;
    switch (choice)
    {
    case 1:{
      cout<<"1. Kromozom indexi: "; cin>>chr1Index;
      cout<<"2. Kromozom indexi: "; cin>>chr2Index;
      Dna->crossOver(chr1Index,chr2Index,"Dna.txt");
      cout<<"Caprazlama islemi basariyla tamamlandi!"<<endl;
      cout<<"Devam etmek icin entera basiniz."<<endl;
      cin.ignore();
      cin.get();
      break;
    }
    case 2:{
      cout<<"Kromozom indexi: "; cin>>chrIndex;
      cout<<"Gen indexi: "; cin>>genIndex;
      Dna->mutate(chrIndex,genIndex);
      cout<<"Mutasyon islemi basariyla tamamlandi!"<<endl;
      cout<<"Devam etmek icin entera basiniz."<<endl;
      cin.ignore();
      cin.get();
      break;    
    }
    case 3:{
      automaticOperations(Dna);
      cout<<"Otomatik islemler gerceklestirildi!"<<endl;
      cout<<"Devam etmek icin entera basiniz."<<endl;
      cin.ignore();
      cin.get();
      break;
    }
    case 4:{
      Dna->display();
      cout<<"Devam etmek icin entera basiniz."<<endl;
      cin.ignore();
      cin.get();
      break;
    }
    case 5:
      break;
    default:
      cout<<"Hatali Secim"<<endl;
      cin.ignore();
      cin.get();
      break;
    }
  }while(choice!=5);
  delete Dna;
  return 0;
}