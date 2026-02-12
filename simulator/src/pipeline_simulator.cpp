#include <iostream>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

struct Instruction
{
    int id;
    string name;

    Instruction(int i, string n)
    {
        id = i;
        name = n;
    }
};

class PipelineSimulator
{
private:

    vector<Instruction> instructions;

    Instruction* IF = nullptr;
    Instruction* ID = nullptr;
    Instruction* EX = nullptr;
    Instruction* MEM = nullptr;
    Instruction* WB = nullptr;

    int cycle;

public:

    PipelineSimulator()
    {
        cycle = 0;
    }

    void loadInstructions(int count)
    {
        for(int i = 0; i < count; i++)
        {
            instructions.push_back(
                Instruction(i, "INST_" + to_string(i))
            );
        }
    }

    void simulate(string filename)
    {
        ofstream file(filename);

        int pc = 0;

        while(pc < instructions.size() ||
              IF || ID || EX || MEM || WB)
        {
            cycle++;

            WB = MEM;
            MEM = EX;
            EX = ID;
            ID = IF;

            if(pc < instructions.size())
                IF = &instructions[pc++];
            else
                IF = nullptr;

            file << "Cycle " << cycle << "\n";

            file << "IF: " << (IF ? IF->name : "EMPTY") << "\n";
            file << "ID: " << (ID ? ID->name : "EMPTY") << "\n";
            file << "EX: " << (EX ? EX->name : "EMPTY") << "\n";
            file << "MEM: " << (MEM ? MEM->name : "EMPTY") << "\n";
            file << "WB: " << (WB ? WB->name : "EMPTY") << "\n\n";
        }

        file.close();
    }
};

int main()
{
    PipelineSimulator sim;

    sim.loadInstructions(20);

    sim.simulate("/Users/pravin/simulator/output/pipeline_result.txt");

    cout << "Pipeline simulation complete.\n";

    return 0;
}
