hepsi: derle calistir

derle:
	g++ -I ./include/ -o ./lib/Node.o -c ./src/Node.cpp
	g++ -I ./include/ -o ./lib/DoublyLinkedList.o -c ./src/DoublyLinkedList.cpp
	g++ -I ./include/ -o ./lib/Chromosome.o -c ./src/Chromosome.cpp
	g++ -I ./include/ -o ./lib/ChromosomeList.o -c ./src/ChromosomeList.cpp
	g++ -I ./include/ -o ./bin/Test ./lib/Node.o ./lib/DoublyLinkedList.o ./lib/Chromosome.o ./lib/ChromosomeList.o ./src/Test.cpp
calistir:
	cls
	./bin/Test