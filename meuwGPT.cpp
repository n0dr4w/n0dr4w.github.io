
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <cctype>
#include <algorithm>

using namespace std;

string prompt;
string firstResponseBuffer;
string mainResponseBuffer;
vector<string> memory;
vector<vector<string>> memoryMain;
vector<string> promptVector;

vector<string> loadMemory(string fileName) {
    vector<string> mems;
    string line;
    ifstream inputFile(fileName);

    if (!inputFile.fail()) {
        while (getline(inputFile, line))
            mems.push_back(line);
    } else {
        cerr << "Could not load parameters!" << endl;
        exit(-1);
    }

    inputFile.close();
    return mems;
}

vector<string> tokenizePrompt(string inputPrompt) {
    vector<string> outputVector;
    stringstream ss(inputPrompt);
    string buffer;

    while (ss >> buffer) {
        transform(buffer.begin(), buffer.end(), buffer.begin(), ::tolower);
        outputVector.push_back(buffer);
    }

    return outputVector;
}

vector<vector<string>> tokenizeMemory(vector<string> memoryBasic) {
    vector<vector<string>> out;

    for (int i = 0; i < memoryBasic.size(); i++) {
        stringstream sstream(memoryBasic[i]);
        string buffer;
        vector<string> temp;

        while (sstream >> buffer) {
            transform(buffer.begin(), buffer.end(), buffer.begin(), ::tolower);
            temp.push_back(buffer);
        }

        out.push_back(temp);
    }

    return out;
}

string processPrompt(vector<string> inputPrompt) {
    int highestPriority = 0;
    int highestIndex = -1;

    for (int i = 0; i < memoryMain.size(); i++) {
        int priority = 0;

        for (int j = 0; j < inputPrompt.size(); j++) {
            for (int k = 0; k < memoryMain[i].size(); k++) {
                if (inputPrompt[j] == memoryMain[i][k]) {
                    priority++;
                    break;
                }
            }
        }

        if (priority > highestPriority) {
            highestPriority = priority;
            highestIndex = i;
        }
    }

    if (highestIndex == -1)
        return "I don't know";

    return memory[highestIndex];
}

int main(int argc, char** argv) {

    cout << "meuwGPT v0.25 Infdev" << endl;

    memory = loadMemory("data.dat");
    memoryMain = tokenizeMemory(memory);

    while (prompt != "exit") {
        cout << ":>";

        getline(cin, prompt);

        transform(prompt.begin(), prompt.end(), prompt.begin(), ::tolower);

        if (prompt == "exit")
            break;

        promptVector = tokenizePrompt(prompt);

        firstResponseBuffer = processPrompt(promptVector);

        if (!firstResponseBuffer.empty())
            firstResponseBuffer[0] = toupper(firstResponseBuffer[0]);

        cout << "meuwGPT: " << firstResponseBuffer << "." << endl;
    }

    return 0;
}
