#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;

#define DRAM_SIZE (64 * 1024 * 1024)

//////////////////////////////////////////////////////////////
// CACHE TYPES
//////////////////////////////////////////////////////////////

enum CacheType
{
    DIRECT,
    SET_ASSOC,
    FULLY_ASSOC
};

//////////////////////////////////////////////////////////////
// CACHE BLOCK
//////////////////////////////////////////////////////////////

struct CacheBlock
{
    unsigned int tag;
    bool valid;
    unsigned int timestamp;

    CacheBlock()
    {
        valid = false;
        tag = 0;
        timestamp = 0;
    }
};

//////////////////////////////////////////////////////////////
// CACHE SIMULATOR CLASS
//////////////////////////////////////////////////////////////

class CacheSimulator
{
private:

    int cacheSizeBytes;
    int blockSizeBytes;
    int numBlocks;
    int numSets;
    int associativity;

    unsigned long hits;
    unsigned long misses;

    unsigned int globalTime;

    vector<vector<CacheBlock>> cache;

public:

    //////////////////////////////////////////////////////////
    // CONSTRUCTOR
    //////////////////////////////////////////////////////////

    CacheSimulator(int cacheKB,
                   int blockSize,
                   CacheType type,
                   int ways)
    {
        cacheSizeBytes = cacheKB * 1024;
        blockSizeBytes = blockSize;

        numBlocks = cacheSizeBytes / blockSizeBytes;

        if(type == DIRECT)
        {
            associativity = 1;
            numSets = numBlocks;
        }
        else if(type == SET_ASSOC)
        {
            associativity = ways;
            numSets = numBlocks / ways;
        }
        else
        {
            associativity = numBlocks;
            numSets = 1;
        }

        cache.resize(numSets, vector<CacheBlock>(associativity));

        hits = 0;
        misses = 0;
        globalTime = 0;
    }

    //////////////////////////////////////////////////////////
    // REALISTIC TRACE GENERATOR
    //////////////////////////////////////////////////////////

    unsigned int generateAddress()
    {
        static unsigned int base = rand() % 8192;

        int pattern = rand() % 3;

        if(pattern == 0)
        {
            // spatial locality
            return base + (rand() % 256);
        }
        else if(pattern == 1)
        {
            // medium range locality
            return rand() % (256 * 1024);
        }
        else
        {
            // full random
            return rand() % DRAM_SIZE;
        }
    }

    //////////////////////////////////////////////////////////
    // SAVE TRACE TO FILE
    //////////////////////////////////////////////////////////

    void generateTrace(string filename, int count)
    {
        ofstream file(filename);

        if(!file)
        {
            cout << "Error creating trace file\n";
            return;
        }

        for(int i = 0; i < count; i++)
        {
            file << generateAddress() << "\n";
        }

        file.close();

        cout << "Trace saved to " << filename << endl;
    }

    //////////////////////////////////////////////////////////
    // ADDRESS DECODE
    //////////////////////////////////////////////////////////

    unsigned int getIndex(unsigned int addr)
    {
        unsigned int blockAddr = addr / blockSizeBytes;
        return blockAddr % numSets;
    }

    unsigned int getTag(unsigned int addr)
    {
        unsigned int blockAddr = addr / blockSizeBytes;
        return blockAddr / numSets;
    }

    //////////////////////////////////////////////////////////
    // CACHE ACCESS
    //////////////////////////////////////////////////////////

    void access(unsigned int addr)
    {
        globalTime++;

        unsigned int index = getIndex(addr);
        unsigned int tag = getTag(addr);

        // check hit
        for(int i = 0; i < associativity; i++)
        {
            if(cache[index][i].valid &&
               cache[index][i].tag == tag)
            {
                hits++;
                cache[index][i].timestamp = globalTime;
                return;
            }
        }

        // miss
        misses++;

        // find LRU victim
        int victim = 0;

        for(int i = 1; i < associativity; i++)
        {
            if(cache[index][i].timestamp <
               cache[index][victim].timestamp)
            {
                victim = i;
            }
        }

        cache[index][victim].valid = true;
        cache[index][victim].tag = tag;
        cache[index][victim].timestamp = globalTime;
    }

    //////////////////////////////////////////////////////////
    // RUN TRACE
    //////////////////////////////////////////////////////////

    void runTrace(string filename)
    {
        ifstream file(filename);

        if(!file)
        {
            cout << "Error opening trace file\n";
            return;
        }

        unsigned int addr;

        while(file >> addr)
        {
            access(addr);
        }

        file.close();
    }

    //////////////////////////////////////////////////////////
    // GET HIT RATE
    //////////////////////////////////////////////////////////

    double getHitRate()
    {
        return (double)hits / (hits + misses) * 100.0;
    }
};

//////////////////////////////////////////////////////////////
// MAIN PROGRAM
//////////////////////////////////////////////////////////////

int main()
{
    srand(time(0));

    string traceFile = "/Users/pravin/simulator/input/trace.txt";

    //////////////////////////////////////////////////////////
    // STEP 1: GENERATE TRACE
    //////////////////////////////////////////////////////////

    CacheSimulator traceGen(16, 64, DIRECT, 1);

    traceGen.generateTrace(traceFile, 200000);

    //////////////////////////////////////////////////////////
    // STEP 2: RUN CACHE COMPARISON
    //////////////////////////////////////////////////////////

    ofstream result("/Users/pravin/simulator/output/cache_result.txt");

    result << "===== Cache Comparison =====\n\n";

    CacheSimulator direct(16,64,DIRECT,1);
    direct.runTrace(traceFile);

    CacheSimulator setAssoc(16,64,SET_ASSOC,4);
    setAssoc.runTrace(traceFile);

    CacheSimulator fully(16,64,FULLY_ASSOC,1);
    fully.runTrace(traceFile);

    result << "Direct Mapped Hit Rate: "
           << direct.getHitRate() << "%\n";

    result << "4-Way Set Associative Hit Rate: "
           << setAssoc.getHitRate() << "%\n";

    result << "Fully Associative Hit Rate: "
           << fully.getHitRate() << "%\n";

    result.close();

    //////////////////////////////////////////////////////////
    // STEP 3: EXPORT CSV FOR GRAPH
    //////////////////////////////////////////////////////////

    ofstream csv("/Users/pravin/simulator/docs/reports/cache_hit_rate.csv");

    csv << "CacheSizeKB,Direct,SetAssociative,FullyAssociative\n";

    int sizes[] = {4, 8, 16, 32, 64, 128};

    for(int size : sizes)
    {
        CacheSimulator d(size,64,DIRECT,1);
        d.runTrace(traceFile);

        CacheSimulator s(size,64,SET_ASSOC,4);
        s.runTrace(traceFile);

        CacheSimulator f(size,64,FULLY_ASSOC,1);
        f.runTrace(traceFile);

        csv << size << ","
            << d.getHitRate() << ","
            << s.getHitRate() << ","
            << f.getHitRate() << "\n";
    }

    csv.close();

    //////////////////////////////////////////////////////////

    cout << "\nSimulation complete.\n";
    cout << "Results saved to output/cache_result.txt\n";
    cout << "Graph data saved to docs/reports/cache_hit_rate.csv\n";

    return 0;
}
