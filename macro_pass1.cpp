#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <unordered_map>
#include <iomanip>
using namespace std;

struct MNT {
    string name;
    int pp = 0;         // Positional parameters count
    int kp = 0;         // Keyword parameters count
    int mdtp;           // MDT pointer
    int kpdtp;          // KPDTAB pointer
    vector<string> params;  // All parameters in order
};

struct KPDTAB {
    string name;
    string defaultValue;
};

struct MDT {
    string opcode;
    string operand1;
    string operand2;
};

vector<string> split(const string& str, char delimiter) {
    vector<string> tokens;
    stringstream ss(str);
    string token;
    while (getline(ss, token, delimiter)) {
        if (!token.empty()) tokens.push_back(token);
    }
    return tokens;
}

string trim(const string& str) {
    size_t start = str.find_first_not_of(" \t");
    if (start == string::npos) return "";
    size_t end = str.find_last_not_of(" \t");
    return str.substr(start, end - start + 1);
}

void printMNT(const vector<MNT>& mnt) {
    cout << "\n=== MACRO NAME TABLE (MNT) ===" << endl;
    cout << left << setw(10) << "Name" << setw(4) << "PP" << setw(4) << "KP" 
         << setw(6) << "MDTP" << setw(8) << "KPDTP" << setw(15) << "Parameters" << endl;
    cout << string(50, '-') << endl;
    
    for (size_t i = 0; i < mnt.size(); i++) {
        cout << left << setw(10) << mnt[i].name
             << setw(4) << mnt[i].pp
             << setw(4) << mnt[i].kp
             << setw(6) << mnt[i].mdtp
             << setw(8) << mnt[i].kpdtp;
        
        for (const string& param : mnt[i].params) {
            cout << param << " ";
        }
        cout << endl;
    }
}

void printKPDTAB(const vector<KPDTAB>& kpdtab) {
    cout << "\n=== KEYWORD PARAMETER DEFAULT TABLE (KPDTAB) ===" << endl;
    cout << left << setw(6) << "Index" << setw(15) << "Parameter" << "Default Value" << endl;
    cout << string(40, '-') << endl;
    
    for (size_t i = 0; i < kpdtab.size(); i++) {
        cout << left << setw(6) << i
             << setw(15) << kpdtab[i].name
             << (kpdtab[i].defaultValue.empty() ? "NULL" : kpdtab[i].defaultValue) << endl;
    }
}

void printMDT(const vector<MDT>& mdt) {
    cout << "\n=== MACRO DEFINITION TABLE (MDT) ===" << endl;
    cout << left << setw(6) << "Index" << setw(8) << "Opcode" << setw(12) << "Operand1" << "Operand2" << endl;
    cout << string(40, '-') << endl;
    
    for (size_t i = 0; i < mdt.size(); i++) {
        cout << left << setw(6) << i
             << setw(8) << mdt[i].opcode
             << setw(12) << mdt[i].operand1
             << mdt[i].operand2 << endl;
    }
}

int main() {
    vector<MNT> mnt;
    vector<KPDTAB> kpdtab;
    vector<MDT> mdt;
    
    ifstream input("macro.txt");
    ofstream intermediate("intermediate.txt");
    
    if (!input.is_open()) {
        cout << "Error: Cannot open macro.txt" << endl;
        return 1;
    }
    
    string line;
    bool inMacro = false;
    MNT currentMacro;
    unordered_map<string, int> paramIndex;  // parameter name to index mapping
    
    cout << "MACRO PROCESSOR - PASS 1" << endl;
    cout << "=========================" << endl;
    
    while (getline(input, line)) {
        line = trim(line);
        if (line.empty()) continue;
        
        vector<string> tokens = split(line, ' ');
        
        if (tokens[0] == "MACRO") {
            inMacro = true;
            // Read next line for macro header
            getline(input, line);
            line = trim(line);
            vector<string> headerTokens = split(line, ' ');
            
            currentMacro = MNT{};
            currentMacro.name = headerTokens[0];
            currentMacro.mdtp = mdt.size();
            currentMacro.kpdtp = kpdtab.size();
            paramIndex.clear();
            
            // Process parameters
            if (headerTokens.size() > 1) {
                vector<string> params = split(headerTokens[1], ',');
                for (const string& param : params) {
                    string cleanParam = param;
                    if (cleanParam[0] == '&') cleanParam = cleanParam.substr(1);
                    
                    if (cleanParam.find('=') != string::npos) {
                        // Keyword parameter
                        vector<string> keyValue = split(cleanParam, '=');
                        string paramName = keyValue[0];
                        string defaultVal = (keyValue.size() > 1) ? keyValue[1] : "";
                        
                        currentMacro.params.push_back(paramName);
                        paramIndex[paramName] = currentMacro.params.size() - 1;
                        currentMacro.kp++;
                        
                        KPDTAB entry = {paramName, defaultVal};
                        kpdtab.push_back(entry);
                    } else {
                        // Positional parameter
                        currentMacro.params.push_back(cleanParam);
                        paramIndex[cleanParam] = currentMacro.params.size() - 1;
                        currentMacro.pp++;
                    }
                }
            }
            
        } else if (tokens[0] == "MEND") {
            // End of macro definition
            MDT entry = {"MEND", "", ""};
            mdt.push_back(entry);
            mnt.push_back(currentMacro);
            inMacro = false;
            
        } else if (inMacro) {
            // Macro body instruction
            MDT entry;
            entry.opcode = tokens[0];
            
            if (tokens.size() > 1) {
                vector<string> operands = split(tokens[1], ',');
                
                if (operands.size() >= 1) {
                    string op1 = operands[0];
                    if (op1[0] == '&') {
                        string paramName = op1.substr(1);
                        if (paramIndex.find(paramName) != paramIndex.end()) {
                            entry.operand1 = "#" + to_string(paramIndex[paramName]);
                        } else {
                            entry.operand1 = op1;
                        }
                    } else {
                        entry.operand1 = op1;
                    }
                }
                
                if (operands.size() >= 2) {
                    string op2 = operands[1];
                    if (op2[0] == '&') {
                        string paramName = op2.substr(1);
                        if (paramIndex.find(paramName) != paramIndex.end()) {
                            entry.operand2 = "#" + to_string(paramIndex[paramName]);
                        } else {
                            entry.operand2 = op2;
                        }
                    } else {
                        entry.operand2 = op2;
                    }
                }
            }
            
            mdt.push_back(entry);
            
        } else {
            // Regular instruction - write to intermediate file
            intermediate << line << endl;
        }
    }
    
    input.close();
    intermediate.close();
    
    // Print all tables
    printMNT(mnt);
    printKPDTAB(kpdtab);
    printMDT(mdt);
    
    cout << "\n=== INTERMEDIATE CODE ===" << endl;
    ifstream interFile("intermediate.txt");
    string interLine;
    while (getline(interFile, interLine)) {
        cout << interLine << endl;
    }
    interFile.close();
    
    cout << "\nPass 1 completed successfully!" << endl;
    cout << "Tables and intermediate code generated." << endl;
    
    return 0;
}