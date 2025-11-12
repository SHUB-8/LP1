#include <iostream>
#include <fstream>
#include <vector>
#include <stack>
#include <string>
#include <sstream>
#include <unordered_map>
#include <algorithm>
#include <cctype>
using namespace std;

vector<string> label;
vector<string> opcode;
vector<pair<string,string>> operands;
unordered_map<string,pair<string,int>> opcodeMap;       // Map for Opcodes
unordered_map<string,int> regMap;                       // Map for Register codes
unordered_map<string,int> cndcdMap;                     // Map for special statements
vector<int> lc;                                         // Location Counter for each instruction
vector<pair<string,int>> instruct;                      // Intermediate Code for opcodes
vector<string> opernds;                                 // Intermediate Code for operands
unordered_map<string,pair<int,int>> symtab;             // Symbol Table
unordered_map<string,vector<pair<int,int>>> litab;      // Literal Table
stack<int> pooltab;                                     // Pool Table


void make_tables()
{
    opcodeMap["STOP"]=(make_pair("IS",0));
    opcodeMap["ADD"]=(make_pair("IS",1));
    opcodeMap["SUB"]=(make_pair("IS",2));
    opcodeMap["MULT"]=(make_pair("IS",3));
    opcodeMap["MOVER"]=(make_pair("IS",4));
    opcodeMap["MOVEM"]=(make_pair("IS",5));
    opcodeMap["COMP"]=(make_pair("IS",6));
    opcodeMap["BC"]=(make_pair("IS",7));
    opcodeMap["DIV"]=(make_pair("IS",8));
    opcodeMap["READ"]=(make_pair("IS",9));
    opcodeMap["PRINT"]=(make_pair("IS",10));
    opcodeMap["START"]=(make_pair("AD",1));
    opcodeMap["END"]=(make_pair("AD",2));
    opcodeMap["ORIGIN"]=(make_pair("AD",3));
    opcodeMap["EQU"]=(make_pair("AD",4));
    opcodeMap["LTORG"]=(make_pair("AD",5));
    opcodeMap["DC"]=(make_pair("DL",1));
    opcodeMap["DS"]=(make_pair("DL",2));

    regMap["AREG"]=1;
    regMap["BREG"]=2;
    regMap["CREG"]=3;
    regMap["DREG"]=4;

    cndcdMap["LT"]=1;
    cndcdMap["LE"]=2;
    cndcdMap["EQ"]=3;
    cndcdMap["GT"]=4;
    cndcdMap["GE"]=5;
    cndcdMap["ANY"]=6;
}

vector<string> splitLine(const string& line)
{
    istringstream iss(line);
    vector<string> tokens;
    string token;
    while (iss >> token)
    {
        tokens.push_back(token);
    }
    return tokens;
}

pair<string, string> splitOperands(const string& operandStr)
{
    string s1, s2;
    size_t commaPos = operandStr.find(',');
    if (commaPos == string::npos)
    {
        return {operandStr, ""};
    }
    s1 = operandStr.substr(0, commaPos);
    s2 = operandStr.substr(commaPos + 1);
    s1.erase(s1.find_last_not_of(" \t") + 1);
    s1.erase(0, s1.find_first_not_of(" \t"));
    s2.erase(s2.find_last_not_of(" \t") + 1);
    s2.erase(0, s2.find_first_not_of(" \t"));
    return {s1, s2};
}

void parse_source_code()
{
    ifstream file("assembly_code.txt");
    if (!file.is_open()) {
        cerr << "Error opening assembly_code.txt" << endl;
        return;
    }

    string line;
    while (getline(file, line))
    {
        size_t comment_pos = line.find(';');
        if (comment_pos != string::npos)
        {
            line = line.substr(0, comment_pos);
        }
        line.erase(0, line.find_first_not_of(" \t"));
        line.erase(line.find_last_not_of(" \t") + 1);
        if (line.empty()) continue;

        vector<string> tokens = splitLine(line);
        string current_label = "";
        string current_opcode = "";
        string operand_str = "";
        int operand_start_index = -1;

        // Check if the first token is a label
        if (tokens.empty()) continue;
        if (opcodeMap.count(tokens[0]))   // No label
        { 
            current_opcode = tokens[0];
            operand_start_index = 1;
        }
        else                              // Label exists
        { 
            current_label = tokens[0];
            if (tokens.size() > 1)
            {
                current_opcode = tokens[1];
                operand_start_index = 2;
            }
            else
            {
                 current_opcode = ""; // Handle label-only lines
            }
        }
        // Reconstruct the complete operand string from the remaining tokens
        if (operand_start_index != -1 && tokens.size() > (size_t)operand_start_index)
        {
            operand_str = tokens[operand_start_index];
            for (size_t i = operand_start_index + 1; i < tokens.size(); ++i)
            {
                operand_str += " " + tokens[i];
            }
        }
        label.push_back(current_label);
        opcode.push_back(current_opcode);
        operands.push_back(splitOperands(operand_str));
    }
    file.close();
}

void display_parsed_code()
{
    cout << "--- Parsed Assembly Code ---" << endl;
    for (size_t i = 0; i < opcode.size(); i++)
    {
        cout << (label[i].empty() ? "-\t" : label[i] + "\t") << opcode[i] << "\t" << operands[i].first << (operands[i].second.empty() ? "" : ", " + operands[i].second) << endl;
    }
    cout << "---------------------------\n" << endl;
}

void allot_lits(int& LC)
{
    bool is_new_pool = false;
    for (auto& lit : litab)
    {
        if (lit.second.back().first == -1) // Check if any literal hasn't been assigned a location yet
        {
            is_new_pool = true;
            break;
        }
    }
    if (!is_new_pool) return;

    int current_pool_start = pooltab.empty() ? 1 : litab.size() + 1;
    pooltab.push(current_pool_start);
    
    for (auto& lit : litab)
    {
        if (lit.second.back().first == -1)
        {
            lit.second.back().first = LC; // Assign a unique address
            LC++;
        }
    }
}

void generate_intermediate_code()
{
    int LC = 0;
    pooltab.push(1);

    for (size_t i = 0; i < opcode.size(); i++)
    {
        if (opcode[i].empty()) continue;

        if (!label[i].empty())
        {
            if (symtab.count(label[i]))
            {
                symtab[label[i]].first = LC;
            }
            else
            {
                symtab[label[i]] = {LC, (int)symtab.size() + 1};
            }
        }

        string op_class = opcodeMap.count(opcode[i]) ? opcodeMap[opcode[i]].first : "";
        int op_code = opcodeMap.count(opcode[i]) ? opcodeMap[opcode[i]].second : -1;
        instruct.push_back({op_class, op_code});

        if (op_class == "AD")
        {
            lc.push_back(-1);
            string codeBuff = "";
            if (opcode[i] == "START")
            {
                if (!operands[i].first.empty()) LC = stoi(operands[i].first);
                codeBuff = "(C," + operands[i].first + ")";
            }
            else if (opcode[i] == "END")
            {
                allot_lits(LC);
                opernds.push_back("");
                return;
            }
            else if (opcode[i] == "LTORG")
            {
                allot_lits(LC);
                opernds.push_back("");
            }
            else if (opcode[i] == "ORIGIN")
            {
                string expr = operands[i].first;
                expr.erase(remove(expr.begin(), expr.end(), ' '), expr.end());
                size_t op_pos = expr.find_first_of("+-*/");
                if (op_pos != string::npos)
                {
                    string sym = expr.substr(0, op_pos);
                    int val = stoi(expr.substr(op_pos + 1));
                    char op = expr[op_pos];
                    int base = symtab[sym].first;
                    switch(op)
                    {
                        case '+': LC = base + val; break;
                        case '-': LC = base - val; break;
                    }
                    codeBuff = "(S," + to_string(symtab[sym].second) + ")" + op + to_string(val);
                }
                else
                {
                    LC = symtab[expr].first;
                    codeBuff = "(S," + to_string(symtab[expr].second) + ")";
                }
            }
            else if (opcode[i] == "EQU")
            {
                symtab[label[i]].first = symtab[operands[i].first].first;
                codeBuff = "(S," + to_string(symtab[operands[i].first].second) + ")";
            }
            opernds.push_back(codeBuff);
        } 
        else if (op_class == "DL")
        { 
            lc.push_back(LC);
            if (opcode[i] == "DC")
            {
                string constant_val = operands[i].first;
                constant_val.erase(remove(constant_val.begin(), constant_val.end(), '\''), constant_val.end());
                opernds.push_back("(C," + constant_val + ")");
                LC++;
            } 
            else if (opcode[i] == "DS")
            {
                opernds.push_back("(C," + operands[i].first + ")");
                LC += stoi(operands[i].first);
            }
        } 
        else if (op_class == "IS")
        { 
            lc.push_back(LC);
            string buff = "";
            string op1 = operands[i].first;
            string op2 = operands[i].second;

            if (opcode[i] == "STOP")
            {
                opernds.push_back(""); LC++; continue;
            }

            if (regMap.count(op1))
            {
                buff += "(" + to_string(regMap[op1]) + ")";
            }
            else if (cndcdMap.count(op1))
            {
                buff += "(" + to_string(cndcdMap[op1]) + ")";
            }

            if (!op2.empty())
            {
                if (op2[0] == '=')
                {
                    if (litab.find(op2) == litab.end())
                    {
                        // Add a new literal entry with a new unique index
                        litab[op2].push_back({-1, (int)litab[op2].size() + 1});
                    }
                    buff += " (L," + to_string(litab[op2].back().second) + ")";
                }
                else
                {
                    if (symtab.find(op2) == symtab.end())
                    {
                        symtab[op2] = {-1, (int)symtab.size() + 1};
                    }
                    buff += " (S," + to_string(symtab[op2].second) + ")";
                }
            }
            else if (!op1.empty() && !regMap.count(op1) && !cndcdMap.count(op1))
            {
                if (symtab.find(op1) == symtab.end())
                {
                    symtab[op1] = {-1, (int)symtab.size() + 1};
                }
                buff += "(S," + to_string(symtab[op1].second) + ")";
            }
            opernds.push_back(buff);
            LC++;
        }
    }
}

vector<pair<int,int>> mach_opcode;
vector<int> reg_opcode;
vector<int> adrs;
void generate_machine_code()
{
    int LC2=0;
    for(size_t i=0;i<instruct.size();i++)
    {
        if(instruct[i].first=="AD")
        {
            mach_opcode.push_back({NULL,NULL});
            reg_opcode.push_back(NULL);
            adrs.push_back(NULL);
            continue;
        }
        mach_opcode.push_back({lc[i],instruct[i].second});
        if(opernds[i].empty())
        {
            reg_opcode.push_back(0);
            adrs.push_back(0);
            continue;
        }
        else if(opernds[i][1]=='1' || opernds[i][1]=='2' || opernds[i][1]=='3' || opernds[i][1]=='4')
        {
            reg_opcode.push_back(opernds[i][1]-'0');
        }
        else
        {
            reg_opcode.push_back(0);
        }
        
    }
}

void display_output()
{
    cout << "--- Intermediate Code ---\n";
    cout << "LC\tOpcode\t\tOperands\n";
    for (size_t i = 0; i < instruct.size(); ++i)
    {
        if (instruct[i].first.empty() || instruct[i].second == -1) continue;
        if (lc[i] != -1) cout << lc[i];
        else cout << "--";
        cout << "\t(" << instruct[i].first << "," << instruct[i].second << ")\t\t" << opernds[i] << endl;
    }

    cout << "\n\n--- Symbol Table ---\n";
    cout << "Index\tSymbol\tAddress\n";
    vector<pair<string, pair<int, int>>> sorted_sym(symtab.begin(), symtab.end());
    sort(sorted_sym.begin(), sorted_sym.end(), [](auto &left, auto &right)
    {
        return left.second.second < right.second.second;
    });
    for (const auto& s : sorted_sym)
    {
        cout << s.second.second << "\t" << s.first << "\t" << s.second.first << endl;
    }

    cout << "\n\n--- Literal Table ---\n";
    cout << "Index\tLiteral\tAddress\n";
    vector<pair<string, vector<pair<int, int>>>> sorted_lit(litab.begin(), litab.end());
    sort(sorted_lit.begin(), sorted_lit.end(), [](auto &left, auto &right)
    {
        return left.second.front().second < right.second.front().second;
    });
    for (const auto& l : sorted_lit)
    {
        for(int i=0;i<l.second.size();i++)
        {
            cout << l.second[i].second << "\t" << l.first << "\t" << l.second[i].first << endl;
        }
    }

    cout << "\n\n--- Pool Table ---\n";
    cout << "Pool Start Index\n";
    stack<int> temp = pooltab;
    vector<int> pools;
    while (!temp.empty())
    {
        pools.push_back(temp.top());
        temp.pop();
    }
    reverse(pools.begin(), pools.end());
    for (int p : pools) cout << "#" << p << endl;
}

int main()
{
    make_tables();
    parse_source_code();
    display_parsed_code();
    generate_intermediate_code();
    display_output();

    return 0;
}