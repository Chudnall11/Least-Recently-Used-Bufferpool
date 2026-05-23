//<Citations if necessary> --
/*  Sources - Websites I used to help me code were
* W3school.com
* stackoverflow.com
* Github
* geeksforgeeks.com
* cplusplus.com
*/ 

#include "BufferPoolADT.h"
#include "BufferBlock.h"
#include "constants.h"
#include <fstream>
#include <list>
#include <unordered_map>

//class implementation
class LRUBufferPool : public BufferPoolADT {
private:
    std::fstream dataFile;
    std::list<int> lruOrder; 
    std::unordered_map<int, BufferBlock*> blockMap;
    const int poolSize;
    const int blockSize;

    //loads a block 
    void loadBlock(int blockID) {
        if (blockMap.size() >= poolSize) {
            int lruID = lruOrder.back();
            lruOrder.pop_back();
            delete blockMap[lruID];
            blockMap.erase(lruID);
        }

        //read from file
        char* blockData = new char[blockSize];
        dataFile.seekg(blockID * blockSize, std::ios::beg);
        dataFile.read(blockData, blockSize);

        if (dataFile.fail() && !dataFile.eof()) {
            delete[] blockData;
            std::cerr << "Error: Failed to read block " << blockID << ". File not found or inaccessible." << std::endl;
            return; 
        }


        //adds to pool
        BufferBlock* newBlock = new BufferBlock(blockData, blockSize);
        newBlock->setID(blockID);
        blockMap[blockID] = newBlock;
        lruOrder.push_front(blockID);
    }

public:
    //constructor
    LRUBufferPool(std::string filename, int poolSize = POOL_SIZE, int blockSize = BLOCKSIZE)
        : poolSize(poolSize), blockSize(blockSize) {

        dataFile.open(filename, std::ios::in | std::ios::binary);
        if (!dataFile.is_open()) {
            throw std::runtime_error("Failed to open file: " + filename);
        }

        for (int i = 0; i < poolSize; i++) {
            loadBlock(i);
        }
    }

	//destructor
    ~LRUBufferPool() override {
        if (dataFile.is_open()) {
            dataFile.close();
        }
        for (auto& pair : blockMap) {
            delete pair.second;
        }
    }

    //gets bytes from pool
    void getBytes(char* space, int sz, int pos) override {
        int blockID = pos / blockSize;
        int offset = pos % blockSize;

        //load block
        if (blockMap.find(blockID) == blockMap.end()) {
            loadBlock(blockID);
        }
        else {
			//order update
            lruOrder.remove(blockID);
            lruOrder.push_front(blockID);
        }

        blockMap[blockID]->getData(offset, sz, space);
    }

	//print buffer block order
    void printBufferBlockOrder() override {
        std::cout << "My buffer block order from most recently used to LRU is:\n\t";
        for (int id : lruOrder) {
            std::cout << id << ", ";
        }
        std::cout << std::endl;
    }

	//returns the least recently used block
    int getLRUBlockID() override {
        return lruOrder.back();
    }
};