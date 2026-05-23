#include "BufferBlockADT.h"
#include <cstring>

class BufferBlock : public BufferblockADT {
private:
    char* block;
    int blockID;
    int blockSize;

public:

	//constructor
    BufferBlock(char* data = nullptr, int sz = 4096)
        : block(data), blockID(-1), blockSize(sz) {}

    //destructor
    ~BufferBlock() override {
        delete[] block;
    }

    void getData(int pos, int sz, char* space) override {
        if (pos + sz > blockSize) {
            throw std::out_of_range("Attempt to read beyond block boundary");
        }
        memcpy(space, block + pos, sz);
    }
	//Accesors
    void setID(int id) override { blockID = id; }
    int getID() const override { return blockID; }
    int getBlocksize() const override { return blockSize; }
    char* getBlock() const override { return block; }
    void setBlock(char* blk) override { block = blk; }
};