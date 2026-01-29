#include <iostream>
#include <vector>
#include <string>

using namespace std;

class GATE {
public:
    bool AND(int a, int b) {return (a == 1 && b == 1);}
    bool NAND(int a, int b) { return !(a == 1 && b == 1);}
    bool OR(int a, int b) {return (a == 1 || b == 1);}
    bool NOR(int a, int b) { return (a == 0 || b == 0);}
    bool XOR(int a, int b) {return (a != b);}
};

struct AdderResult {
    int sum;
    int carry;
};

class FUNC {
public:
    GATE gate;

    AdderResult half_adder(int a, int b) {
        int s = gate.XOR(a, b);
        int c = gate.AND(a, b);
        return {s, c};
    };
    AdderResult full_adder(int a, int b, int cin) {
        AdderResult ha1 = half_adder(a, b);
        AdderResult ha2 = half_adder(ha1.sum, cin);

        int final_carry = gate.OR(ha1.carry, ha2.carry);
        return {ha2.sum, final_carry};
    };

    vector<int> four_bit_adder(vector<int> a, vector<int> b) {
        vector<int> result_bits(4);
        int carry = 0;

        for (int i = 3; i >= 0; i--) {
            AdderResult res = full_adder(a[i], b[i], carry);
            result_bits[i] = res.sum;
            carry = res.carry;
        }
        return result_bits;
    }
};


struct DATA {
    vector<vector<int>> arrA = {
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    };
};
