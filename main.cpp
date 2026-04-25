#include <iostream>
#include <string>
using namespace std;

bool validateInput(const string& instruction) {
    if (instruction.length() != 32) return false;
    for (char c : instruction) {
        if (c != '0' && c != '1') return false;
    }
    return true;
}

int binaryToDecimal(const string& bin) {
    int result = 0;
    for (char c : bin) {
        result = result * 2 + (c - '0');
    }
    return result;
}


int binaryToSignedDecimal(string bin) {
    if (bin[0] == '0') return binaryToDecimal(bin);

    int value = binaryToDecimal(bin);
    int n = static_cast<int>(bin.length());
    return value - (1 << n);
}

string regName(const string& bin5) {
    return "x" + to_string(binaryToDecimal(bin5));
}

string detectType(const string& opcode) {
    if (opcode == "0110011") return "R";
    if (opcode == "0010011" || opcode == "0000011" || opcode == "1100111") return "I";
    if (opcode == "0100011") return "S";
    if (opcode == "1100011") return "B";
    if (opcode == "0110111" || opcode == "0010111") return "U";
    if (opcode == "1101111") return "J";
    return "UNKNOWN";
}

string decodeR(const string& ins) {
    string funct7 = ins.substr(0, 7);
    string rs2 = ins.substr(7, 5);
    string rs1 = ins.substr(12, 5);
    string funct3 = ins.substr(17, 3);
    string rd = ins.substr(20, 5);

    string op = "unknown-r";
    if (funct3 == "000" && funct7 == "0000000") op = "add";
    else if (funct3 == "000" && funct7 == "0100000") op = "sub";
    else if (funct3 == "100") op = "xor";
    else if (funct3 == "110") op = "or";
    else if (funct3 == "111") op = "and";
    else if (funct3 == "001") op = "sll";
    else if (funct3 == "101" && funct7 == "0000000") op = "srl";
    else if (funct3 == "101" && funct7 == "0100000") op = "sra";
    else if (funct3 == "010") op = "slt";
    else if (funct3 == "011") op = "sltu";

    return op + " " + regName(rd) + " , " + regName(rs1) + " , " + regName(rs2);
}

string decodeI(const string& ins) {
    string imm = ins.substr(0, 12);
    string rs1 = ins.substr(12, 5);
    string funct3 = ins.substr(17, 3);
    string rd = ins.substr(20, 5);
    string opcode = ins.substr(25, 7);

    int immSigned = binaryToSignedDecimal(imm);
    int immUnsigned = binaryToDecimal(imm);

    if (opcode == "0010011") {
        if (funct3 == "000") return "addi " + regName(rd) + " , " + regName(rs1) + " , " + to_string(immSigned);
        if (funct3 == "100") return "xori " + regName(rd) + " , " + regName(rs1) + " , " + to_string(immSigned);
        if (funct3 == "110") return "ori " + regName(rd) + " , " + regName(rs1) + " , " + to_string(immSigned);
        if (funct3 == "111") return "andi " + regName(rd) + " , " + regName(rs1) + " , " + to_string(immSigned);
        if (funct3 == "010") return "slti " + regName(rd) + " , " + regName(rs1) + " , " + to_string(immSigned);
        if (funct3 == "011") return "sltiu " + regName(rd) + " , " + regName(rs1) + " , " + to_string(immUnsigned);
        if (funct3 == "001") return "slli " + regName(rd) + " , " + regName(rs1) + " , " + to_string(binaryToDecimal(ins.substr(7, 5)));
        if (funct3 == "101" && ins.substr(0, 7) == "0000000")
            return "srli " + regName(rd) + " , " + regName(rs1) + " , " + to_string(binaryToDecimal(ins.substr(7, 5)));
        if (funct3 == "101" && ins.substr(0, 7) == "0100000")
            return "srai " + regName(rd) + " , " + regName(rs1) + " , " + to_string(binaryToDecimal(ins.substr(7, 5)));
    }

    if (opcode == "0000011") {
        if (funct3 == "000") return "lb " + regName(rd) + " , " + to_string(immSigned) + "(" + regName(rs1) + ")";
        if (funct3 == "001") return "lh " + regName(rd) + " , " + to_string(immSigned) + "(" + regName(rs1) + ")";
        if (funct3 == "010") return "lw " + regName(rd) + " , " + to_string(immSigned) + "(" + regName(rs1) + ")";
        if (funct3 == "100") return "lbu " + regName(rd) + " , " + to_string(immUnsigned) + "(" + regName(rs1) + ")";
        if (funct3 == "101") return "lhu " + regName(rd) + " , " + to_string(immUnsigned) + "(" + regName(rs1) + ")";
    }

    if (opcode == "1100111" && funct3 == "000") {
        return "jalr " + regName(rd) + " , " + to_string(immSigned) + "(" + regName(rs1) + ")";
    }

    return "unknown-i";
}

string decodeT(const string& ins) {
    string imm11_5 = ins.substr(0, 7);
    string rs2 = ins.substr(7, 5);
    string rs1 = ins.substr(12, 5);
    string funct3 = ins.substr(17, 3);
    string imm4_0 = ins.substr(20, 5);

    string imm = imm11_5 + imm4_0;
    int immSigned = binaryToSignedDecimal(imm);

    if (funct3 == "000") return "sb " + regName(rs2) + " , " + to_string(immSigned) + "(" + regName(rs1) + ")";
    if (funct3 == "001") return "sh " + regName(rs2) + " , " + to_string(immSigned) + "(" + regName(rs1) + ")";
    if (funct3 == "010") return "sw " + regName(rs2) + " , " + to_string(immSigned) + "(" + regName(rs1) + ")";
    return "unknown-s";
}

string decodeB(const string& ins) {
    string rs2 = ins.substr(7, 5);
    string rs1 = ins.substr(12, 5);
    string funct3 = ins.substr(17, 3);

    // B-type imm: imm[12|10:5|4:1|11|0]
    string imm = "";
    imm += ins.substr(0, 1);    // imm[12]
    imm += ins.substr(1, 6);    // imm[10:5]
    imm += ins.substr(20, 4);   // imm[4:1]
    imm += ins.substr(24, 1);   // imm[11]
    imm += "0";

    // reorder to signed-decoder order: imm[12][11][10:5][4:1][0]
    string signedImm = "";
    signedImm += imm.substr(0, 1);   // imm[12]
    signedImm += imm.substr(11, 1);  // imm[11]
    signedImm += imm.substr(1, 6);   // imm[10:5]
    signedImm += imm.substr(7, 4);   // imm[4:1]
    signedImm += imm.substr(12, 1);  // imm[0]

    int branchOffset = binaryToSignedDecimal(signedImm);

    if (funct3 == "000") return "beq " + regName(rs1) + " , " + regName(rs2) + " , " + to_string(branchOffset);
    if (funct3 == "001") return "bne " + regName(rs1) + " , " + regName(rs2) + " , " + to_string(branchOffset);
    if (funct3 == "100") return "blt " + regName(rs1) + " , " + regName(rs2) + " , " + to_string(branchOffset);
    if (funct3 == "101") return "bge " + regName(rs1) + " , " + regName(rs2) + " , " + to_string(branchOffset);
    return "unknown-b";
}

string decodeU(const string& ins);
string decodeJ(const string& ins);

string decode(const string& ins) {
    string opcode = ins.substr(25, 7);
    string type = detectType(opcode);

    if (type == "R") return decodeR(ins);
    if (type == "I") return decodeI(ins);
    if (type == "S") return decodeT(ins);
    if (type == "B") return decodeB(ins);
    if (type == "U") return decodeU(ins);
    if (type == "J") return decodeJ(ins);
    return "Unknown instruction";
}

int main() {
    string ins;

    while (true) {
        cout << "Please enter 32 bit machine code (q = quit): ";
        getline(cin, ins);

        if (ins.empty()) continue;

        if (ins == "q") break;

        if (!validateInput(ins)) {
            cout << "Invalid input. Please enter 32-bit binary.\n";
            continue;
        }

        cout << decode(ins) << "\n";
    }

    return 0;
}


string decodeU(const string& ins) {
    string imm20 = ins.substr(0, 20);
    string rd = ins.substr(20, 5);
    string opcode = ins.substr(25, 7);

    // U-type immediate is placed at bits [31:12], low 12 bits are zero in full value.
    int fullImm = binaryToDecimal(imm20) << 12;
    if (opcode == "0110111") return "lui " + regName(rd) + " , " + to_string(fullImm);
    if (opcode == "0010111") return "auipc " + regName(rd) + " , " + to_string(fullImm);
    return "unknown-u";
}

string decodeJ(const string& ins) {
    string rd = ins.substr(20, 5);

    string imm = "";
    imm += ins.substr(0, 1);    // imm[20]
    imm += ins.substr(12, 8);   // imm[19:12]
    imm += ins.substr(11, 1);   // imm[11]
    imm += ins.substr(1, 10);   // imm[10:1]
    imm += "0";

    int offset = binaryToSignedDecimal(imm);
    return "jal " + regName(rd) + " , " + to_string(offset);
}