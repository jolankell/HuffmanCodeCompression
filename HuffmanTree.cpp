
#include <string>
#include <vector>
#include <fstream> 
#include <iostream>
#include <queue>    
#include <algorithm>
#include <iomanip> 
#include <bitset>
#include <unordered_map>
#include <sstream>

#include "HuffmanTree.h"

using namespace std;

inline bool HuffmanTree::getBit(unsigned char byte, int position) const 
{ 
	return (byte  & BITMASK[position]);
}

// Usage
// mybyte = setBit(mybyte,4);
// This sets the bit in position 4
inline unsigned char HuffmanTree::setBit(unsigned char byte, int position) const 
{
	return  byte | BITMASK[position];
}

void HuffmanTree::printBits(char binary, std::ostream & out) const
{
	for (size_t i = 0; i < sizeof(char) * 8; i++) {
		if (getBit(binary, i)) {
			out << 1;
		}
		else {
			out << 0;
		}
	}
}

void HuffmanTree::printBinary(vector<char> bytes, std::ostream & out) const 
{		
	for (char byte : bytes) 
	{
		printBits(byte, out);
		out << "-";		
	}
	
}

string HuffmanTree::getCode(char letter) const 
{	
	string code = "";

	code = codeLookup.at(letter);
	
	return code;
}

void HuffmanTree::makeEmpty(BinaryNode *& t) {	
	
	if (root != nullptr) {

		if (t->left != nullptr) {
			makeEmpty(t->left);
		}

		if (t->right != nullptr) {
			makeEmpty(t->right);
		}

		delete t;
	}
}

void HuffmanTree::printTree(BinaryNode *node, std::ostream & out) const 
{
	if (root != nullptr) {

		if (node->left != nullptr) {
			printTree(node->left, out);
		}

		// note: empty spaces in tree causing line wrap around = \n
		out << "Node element: " << node->element << " - Element frequency: " << node->frequency << endl << endl;

		if (node->right != nullptr) {
			printTree(node->right, out);
		}
	}
}

void HuffmanTree::printCodes(BinaryNode *node, std::ostream & out, string code) const
{	
	/*if (root != nullptr) {

		if (node->left != nullptr) {
			printCodes(node->left, out, code + "0");
		}

		if (node->left == nullptr && node->right == nullptr) {
			out << "Character: " << node->element << " - Encoding: " << code << endl << endl;
		}

		if (node->right != nullptr) {
			printCodes(node->right, out, code + "1");
		}
	}*/

	for (auto codes : codeLookup) {
		if (codes.first != '\n') {
			out << "Character: " << codes.first << " - Encoding: " << codes.second << endl << endl;
		}
		else {
			out << "Character: endl" << " - Encoding: " << codes.second << endl << endl;
		}
	}

}


void HuffmanTree::saveTree(BinaryNode * current, string code, ostream& out)
{	
	if (root != nullptr) {

		if (current->left != nullptr) {
			saveTree(current->left, code + "0", out);
		}

		if (current->left == nullptr && current->right == nullptr) {
			if (current->element[0] != EOFCharacter) {
				out << current->element << code << "|";
				codeLookup[current->element[0]] = code;
			}
		}

		if (current->right != nullptr) {
			saveTree(current->right, code + "1", out);
		}
	}
}

// writes tree information to file so the tree can be rebuilt when unzipping
void HuffmanTree::saveTree(std::ostream & compressedFile)
{
	// calls recursive function

	string empty;
	saveTree(root, empty, compressedFile);

	compressedFile << EOFCharacter << codeLookup[EOFCharacter] << "|";

}

void HuffmanTree::saveTree(BinaryNode* node, string code) {
	if (root != nullptr) {

		if (node->left != nullptr) {
			saveTree(node->left, code + "0");
		}

		if (node->left == nullptr && node->right == nullptr) {
			codeLookup[node->element[0]] = code;
		}

		if (node->right != nullptr) {
			saveTree(node->right, code + "1");
		}
	}
}


void HuffmanTree::rebuildTree(BinaryNode * node, string element, string codedRoute) 
{
	
	// TODO: need to write code HuffmanTree::rebuildTree private one

	for (int i = 0; i < codedRoute.size(); i++) {
		if (codedRoute[i] == '1') {
			if (node->right == nullptr) {
				node->right = new BinaryNode("");
			}
			node = node->right;
			continue;
		}
		if (codedRoute[i] == '0') {
			if (node->left == nullptr) {
				node->left = new BinaryNode("");
			}
			node = node->left;
			continue;
		}
	}
	node->element = element;
	codeLookup[element[0]] = codedRoute;

}

string HuffmanTree::rebuildTree(ifstream & compressedFile) {		
	// read info from file
	// use info to build tree
	// calls helper function

	string treeKey, codedRoute, element, readIn;
	
	getline(compressedFile, treeKey, '|');

	while (treeKey[0] != EOFCharacter) {

		element = treeKey[0];
		codedRoute = "";

		for (int i = 1; i < treeKey.size(); i++) {
			codedRoute.push_back(treeKey[i]);
		}

		rebuildTree(root, element, codedRoute);

		getline(compressedFile, treeKey, '|');
	}

	if (treeKey[0] == EOFCharacter) {

		element = treeKey[0];
		codedRoute = "";

		for (int i = 1; i < treeKey.size(); i++) {
			codedRoute.push_back(treeKey[i]);
		}

		rebuildTree(root, element, codedRoute);
	}

	codedRoute = "";
	/*while (getline(compressedFile, readIn)) {
		codedRoute += readIn;
	}*/

	codedRoute = string((istreambuf_iterator<char>(compressedFile)),
		istreambuf_iterator<char>());

	return codedRoute;
}

HuffmanTree::BinaryNode * HuffmanTree::buildTree(string frequencyText) {
	priority_queue<HuffmanTree::BinaryNode *, 
		           vector<HuffmanTree::BinaryNode *>,
				   compareBinaryNodes > nodes;

	unordered_map<string, int> frequencyTable;
	string character;
	BinaryNode* leftChild, * rightChild, * parent = nullptr;
	frequencyText.push_back(EOFCharacter);

	for (int i = 0; i < frequencyText.size(); i++) {
		character = frequencyText[i];
		/*if (character == "\n") {
			character = "";
		}*/
		frequencyTable[character]++;
	}
	//frequencyTable["æ"]++;

	for (auto i : frequencyTable) {
		nodes.push(new BinaryNode(i.first, i.second));
	}

	while (nodes.size() > 1) {
		leftChild = nodes.top(); nodes.pop();
		rightChild = nodes.top(); nodes.pop();
		parent = new BinaryNode((leftChild->element + rightChild->element), (leftChild->frequency + rightChild->frequency), leftChild, rightChild);
		nodes.push(parent);
	}

	return nodes.top();
}

HuffmanTree::HuffmanTree(string& frequencyText) 
{
	//frequencyText.push_back(EOFCharacter);
	root = buildTree(frequencyText);
	saveTree(root, string());   // build the lookupTable for codes...can write later
}

HuffmanTree::HuffmanTree(ifstream & frequencyStream) { 	

	std::string frequencyText( (std::istreambuf_iterator<char>(frequencyStream)), 
		                        std::istreambuf_iterator<char>() );    // builds the frequencyText by using STL iterators
	frequencyStream.close();
	if (frequencyText.size() > 0) {
		//frequencyText.push_back(EOFCharacter);
		root = buildTree(frequencyText);
		saveTree(root, string());   // build the lookupTable for codes
	}
}

HuffmanTree::~HuffmanTree() 
{	
	makeEmpty(root);
	root = nullptr;
}

// print out the char and its encoding
void HuffmanTree::printCodes(std::ostream & out) 
{ 	
	string emptyString;
	printCodes(root, out, emptyString);
	// calls recursive function
}

// prints out the char and frequency
void HuffmanTree::printTree(std::ostream & out) const 
{	
	printTree(root, out);

	// calls recursive function
}

void HuffmanTree::makeEmpty() 
{	
	makeEmpty(root);
}

string HuffmanTree::decode(vector<char> encodedBytes) {
	string decoded = "";

	BinaryNode* pointer = root;

	if (pointer != nullptr) {

		for (int i = 0; i < encodedBytes.size(); i++) {
			if (encodedBytes[i] == '1') {
				pointer = pointer->right;
			}
			else {
				pointer = pointer->left;
			}

			if (pointer->left == nullptr && pointer->right == nullptr) {
				decoded.push_back(pointer->element[0]);
				pointer = root;
			}
		}

	}
	
	return decoded;
}

vector<char> HuffmanTree::encode(string stringToEncode) 
{
	//stringToEncode.push_back(EOFCharacter); // needed when encoding message for file I/O
	
	vector<char> encoded;
	string code;
	int x = 0;

	for (int i = 0; i < stringToEncode.size(); i++) {
		code = codeLookup[stringToEncode[i]];
		for (int j = 0; j < code.size(); j++) {
			encoded.push_back(code[j]);
		}
		/*if (i != stringToEncode.size() - 1) {
			encoded.push_back('-');
		}*/
	}
	
	cout << endl << endl << "Huffman encoding of " << stringToEncode << ": ";

	for (int i = 0; i < encoded.size(); i++) {
		cout << encoded[i];
	}
	cout << endl << endl;

	return encoded;
}

void HuffmanTree::uncompressFile(string compressedFileName, 
								 string uncompressedToFileName) {	
	// TODO: need to write code	HuffmanTree::uncompressFile

	// NOTE: when opening the compressedFile, you need to open in 
	//  binary mode for reading..hmmm..why is that?
	string binaryCodes; unsigned char disectedCh;
	BinaryNode* node = root; bool done = false;
	ofstream fout; fout.open(uncompressedToFileName);
	ifstream fin; //fin.open(compressedFileName);
	fin.open(compressedFileName, std::ios::in | std::ios::binary);
	binaryCodes = rebuildTree(fin);

	for (int i = 0; i < binaryCodes.size(); i++) {
		if (done == true) {
			break;
		}
		disectedCh = binaryCodes[i];

		for (int j = 7; j >= 0; j--) {
			if (getBit(disectedCh, j) == true) {
				node = node->right;
			}
			else {
				node = node->left;
			}
			if (node->right == nullptr && node->left == nullptr) {
				if (node->element[0] != EOFCharacter) {
					/*if (node->element[0] == '\n') {
						fout << endl;
						node = root;
					}*/
					//else {
						fout << node->element;
						node = root;
					//}
				}
				else {
					done = true;
					break;
				}
			}
		}
	}

	fout.close();
	fin.close();
}

void HuffmanTree::compressFile(string compressToFileName, 
							   string uncompressedFileName, bool buildNewTree) {		

	// NOTE: when opening the compressedFile, you need to open in 
	//  binary mode for writing..hmmm..why is that?

	ofstream out; out.open(compressToFileName, ios::out | ios::binary);
	saveTree(out);

	std::ifstream frequencyStream(uncompressedFileName);
	string readIn, readFile;

	while (getline(frequencyStream, readIn)) {
		readFile += readIn;
		readFile += "\n";
	}
	readFile.pop_back();
	readFile.push_back(EOFCharacter);

	string huffCode; unsigned char bitsToChange = 0; int bitIndex = 7;

	for (int i = 0; i < readFile.size(); i++) {
		huffCode = codeLookup[readFile[i]];

		for (int j = 0; j < huffCode.size(); j++) {
			if (huffCode[j] == '1') {
				bitsToChange = setBit(bitsToChange, bitIndex);
			}
			bitIndex--;
			if (bitIndex < 0) {
				out << bitsToChange;
				bitIndex = 7;
				bitsToChange = 0;
			}
		}
	}
	if (bitIndex >= 0) {
		out << bitsToChange;
	}
	out.close();
}


