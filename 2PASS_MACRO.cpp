#include <bits/stdc++.h>
using namespace std;

struct MNT {
    string name;
    int pp = 0, kp = 0, mdtp, kpdtp;
    vector<string> pntab;
    unordered_map<string, int> pnref;
};

struct KPDTAB {
    string kpname;
    string value;
};

struct Operand {
    string param_type = "";
    int param_ind;
};

struct MDT {
    vector<string> label;
    vector<string> opcode;
    vector<Operand> op1;
    vector<Operand> op2;
};

vector<string> split(const string& s, char delimiter) {
    vector<string> tokens;
    string token;
    istringstream tokenStream(s);
    while (getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

unordered_map<string, int> regs;


void print_pntab(const MNT& m) {
    cout << "\nPNTAB for Macro: " << m.name << endl;
    cout << "Index\tParameter Name" << endl;
    for (size_t i = 0; i < m.pntab.size(); ++i) {
        cout << i + 1 << "\t" << m.pntab[i] << endl;
    }
}


void print_mnt(const vector<MNT>& mnt) {
    cout << "\nMacro Name Table (MNT)" << endl;
    cout << left << setw(10) << "Name" << setw(5) << "#PP" << setw(5) << "#KP" << setw(8) << "MDTP" << setw(8) << "KPDTP" << endl;
    for (const auto& m : mnt) {
        cout << left << setw(10) << m.name
             << setw(5) << m.pp
             << setw(5) << m.kp
             << setw(8) << m.mdtp
             << setw(8) << m.kpdtp << endl;
    }
    for (const auto& m : mnt) {
        print_pntab(m);
    }
}


void print_kpdtab(const vector<KPDTAB>& kpdtab) {
    cout << "\nKeyword Parameter Default Table (KPDTAB)" << endl;
    cout << "Index\tParameter\tDefault Value" << endl;
    for (size_t i = 0; i < kpdtab.size(); ++i) {
        cout << i + 1 << "\t" << kpdtab[i].kpname << "\t" << (kpdtab[i].value.empty() ? "NULL" : kpdtab[i].value) << endl;
    }
}


void print_mdt(const MDT& mdt) {
    cout << "\nMacro Definition Table (MDT)" << endl;
    cout << "Index\tOpcode\tOperand 1\tOperand 2" << endl;
    for (size_t i = 0; i < mdt.opcode.size(); ++i) {
        cout << i + 1 << "\t" << left << setw(8) << mdt.opcode[i];
        if (mdt.op1[i].param_type != "") {
            cout << "(" << mdt.op1[i].param_type << ", " << mdt.op1[i].param_ind << ")\t";
        } else {
            cout << "-\t";
        }
        if (mdt.op2[i].param_type != "") {
            cout << "(" << mdt.op2[i].param_type << ", " << mdt.op2[i].param_ind << ")";
        } else {
            cout << "-";
        }
        cout << endl;
    }
}

void pass1(const string& filename, vector<MNT>& mnt, vector<KPDTAB>& kpdtab, MDT& mdt){
    regs["AREG"] = 1; 
    regs["BREG"] = 2; 
    regs["CREG"] = 3; 
    regs["DREG"] = 4; 

    ifstream file(filename);
    ofstream icfile("intermediate.txt");
    bool flag = false;
    string line,line2;
    while(getline(file,line)){
        vector<string> progline = split(line,' ');
        if(progline.empty()) continue;
        if(progline[0] == "MACRO"){
            flag = true;
            getline(file,line2);
            vector<string> mntline = split(line2,' ');
            MNT m1;
            m1.kpdtp = kpdtab.size();
            m1.mdtp = mdt.opcode.size();
            m1.name = mntline[0];
            vector<string> ops = split(mntline[1],',');
            for(string op:ops){
                op = op.substr(1);
                if(op.find('=') != string::npos){
                    m1.kp++;
                    KPDTAB kp;
                    kp.kpname = split(op,'=')[0];
                    m1.pntab.push_back(kp.kpname);
                    if(op.back() != '='){
                        kp.value = split(op,'=')[1];
                    }
                    kpdtab.push_back(kp);
                    m1.pnref[kp.kpname] = m1.pntab.size()-1;
                }else{
                    m1.pntab.push_back(op);
                    m1.pp++;
                    m1.pnref[op] = m1.pntab.size()-1;
                }                
            }
            mnt.emplace_back(m1);
        }else if(flag){
            Operand oper;
            mdt.opcode.push_back(progline[0]);
            if(progline[0] == "MEND"){
                flag = false;
                mdt.op1.push_back(oper);
                mdt.op2.push_back(oper); 
                continue;
            }
            vector<string> ops = split(progline[1],',');
            if(ops.size() == 2){
                Operand oper1,oper2;
                ops[0] = ops[0].substr(1);
                ops[1] = ops[1].substr(1);
                if(regs[ops[0]] != 0){
                    oper1.param_ind = regs[ops[0]];
                    oper1.param_type = "REG";
                }else{
                    oper1.param_ind = mnt.back().pnref[ops[0]];
                    oper1.param_type = "P";
                }
                oper2.param_ind = mnt.back().pnref[ops[1]];
                oper2.param_type = "P";
                mdt.op1.push_back(oper1);
                mdt.op2.push_back(oper2);
            }
            else{
                Operand oper1;
                ops[0] = ops[0].substr(1);
                oper1.param_ind = mnt.back().pnref[ops[0]];
                oper1.param_type = "P";
                mdt.op1.push_back(oper1);
                mdt.op2.push_back(oper);
            }
        }else{
            icfile << line << "\n";
        }
    }
    file.close();
    icfile.close();
    cout << "========= MACRO PROCESSOR PASS 1 OUTPUT =========" << endl;
    print_mnt(mnt);
    print_kpdtab(kpdtab);
    print_mdt(mdt);
    cout << "===============================================" << endl;

    cout << "\nINTERMEDIATE CODE" << endl;
    ifstream icin("intermediate.txt");
    string icline;
    while(getline(icin, icline)) {
        cout << icline << endl;
    }
    icin.close();

}


void pass2(const string& filename, vector<MNT>& mnt, vector<KPDTAB>& kpdtab, MDT& mdt){
    unordered_map<string,MNT> mntlookup;
    for(int i=0;i<mnt.size();i++){
        mntlookup[mnt[i].name] = mnt[i];
    }

    ifstream file(filename);
    ofstream finalfile("final.txt");
    string line;
    cout << "\nMACRO PROCESSOR PASS 2 OUTPUT" << endl;
    while(getline(file,line)){
        vector<string> progline = split(line,' ');
        if(progline.empty()) continue;
        if(mntlookup.find(progline[0]) != mntlookup.end()){
            MNT m1 = mntlookup[progline[0]];
            vector<string> aptab(m1.pntab.size());
            vector<string> ops;
            if(progline.size() > 1)
                ops = split(progline[1],',');
            // Fill positional parameters
            for(int i=0;i<m1.pp;i++){
                if(i < ops.size())
                    aptab[i] = ops[i];
                else
                    aptab[i] = "";
            }
            // Fill keyword parameters
            for(int i=0;i<m1.kp;i++){
                int idx = m1.pp + i;
                if(idx < ops.size() && ops[idx].find('=') != string::npos){
                    aptab[idx] = split(ops[idx],'=')[1];
                }else if(idx < ops.size()){
                    aptab[idx] = ops[idx];
                }else{
                    // Use default from KPDTAB
                    if(m1.kpdtp + i < kpdtab.size())
                        aptab[idx] = kpdtab[m1.kpdtp + i].value;
                    else
                        aptab[idx] = "";
                }
            }
            // Expand macro using MDT
            for(size_t i = m1.mdtp; i < mdt.opcode.size(); ++i){
                if(mdt.opcode[i] == "MEND") break;
                string expanded_line;
                expanded_line += (mdt.label.size() > i ? mdt.label[i] : "");
                expanded_line += " ";
                expanded_line += mdt.opcode[i];
                expanded_line += " ";
                if(mdt.op1[i].param_type == "P"){
                    int pind = mdt.op1[i].param_ind;
                    if(pind >= 0 && pind < aptab.size())
                        expanded_line += aptab[pind];
                    else
                        expanded_line += "-";
                }else if(mdt.op1[i].param_type == "REG"){
                    for(const auto& r : regs){
                        if(r.second == mdt.op1[i].param_ind){
                            expanded_line += r.first;
                            break;
                        }
                    }
                }else{
                    expanded_line += "-";
                }
                expanded_line += ", ";
                if(mdt.op2[i].param_type == "P"){
                    int pind = mdt.op2[i].param_ind;
                    if(pind >= 0 && pind < aptab.size())
                        expanded_line += aptab[pind];
                    else
                        expanded_line += "-";
                }else if(mdt.op2[i].param_type == "REG"){
                    for(const auto& r : regs){
                        if(r.second == mdt.op2[i].param_ind){
                            expanded_line += r.first;
                            break;
                        }
                    }
                }else{
                    expanded_line += "-";
                }
                cout << expanded_line << endl;
                finalfile << expanded_line << endl;
            }
        }else{
            cout << line << "\n";
            finalfile << line << endl;
        }
    }
    cout << "===============================================" << endl;
    finalfile.close();
}

int main()
{
    vector<MNT> mnt;
    vector<KPDTAB> kpdtab;
    MDT mdt;
    pass1("macro.txt", mnt, kpdtab, mdt);
    pass2("intermediate.txt", mnt, kpdtab, mdt);
    return 0;
}