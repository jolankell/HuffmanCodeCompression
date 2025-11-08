// HuffmanCoding.cpp : Defines the entry point for the console application.
//


#include <string>
#include <fstream>
#include <streambuf>
#include <queue>
#include <functional>

#include "HuffmanTree.h"

using namespace std;

int main() {

	//Test 1        
	//cout << "\n\nTest 1\n";
	//cout << "\n\nBuilding the tree from: HHHHEELLLLLLLOO WOOOOORRLLLLLLDP\n";
	//HuffmanTree tree("HHHHEELLLLLLLOO WOOOOORRLLLLLLDP");
	//
	//cout << "\n\nprintTree: \n";
	//tree.printTree();
	//
	//cout << "\n\nprintCodes:\n";
	//tree.printCodes();
	//cout << endl << endl; 

	//cout << "Code L :" <<tree.getCode('L') << endl;
	//cout << "Code D :" << tree.getCode('D') << endl;


	//Test 2
	//cout << "\n\nTest 2\n";
	//vector<char> encoded = tree.encode("HELP"); 
	//tree.printCodes();
	//tree.printBinary(encoded);
	//cout << endl;
	//
	//cout << tree.decode(encoded) << ":" << endl;
	//system("pause");  // LAB 3: Should run up to here with the above functions working with chars '1' and '0' 
						//			instead of making the changes at the binary level

	//Test 3
	//cout << "\n\nTest 3\n";
	//std::ifstream frequencyStream("Bigo.txt");
	//HuffmanTree tree2(frequencyStream);
	//tree2.printTree();
	//tree2.printCodes();

	//tree2.compressFile("Bigo.bin", "Bigo.txt");
	//tree2.printCodes();
	////tree2.uncompressFile("BigO.bin", "BigORebuilt.txt");
	//tree2.printTree();
	//tree2.printCodes();

	////Test 4
	cout << "\n\nTest 4\n";
	std::ifstream frequencyStream2("20000leagues.txt");
	HuffmanTree tree3(frequencyStream2);
	tree3.printTree();
	tree3.printCodes();
	cout << "Code L :" << tree3.getCode('L') << endl;
	tree3.compressFile("20000leaguesComp.bin" ,"20000leagues.txt",true);
	tree3.uncompressFile("20000leaguesComp.bin", "20000leaguesRebuilt.txt");
	tree3.printTree();
	tree3.printCodes();

	// Try Other Files

	//// read in text file create string - might be useful
	//std::ifstream bigtext("20000leagues.txt");
	//std::string big((std::istreambuf_iterator<char>(bigtext)), 
	//				   std::istreambuf_iterator<char>());

	cout << endl;
	system("pause");
	return 0;
}

