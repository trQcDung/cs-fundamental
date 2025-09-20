// C++ program to implement
// the above approach
#include <bits/stdc++.h>
typedef unsigned long long ull;

using namespace std;

class BigInt{
    string digits;
public:

    
    BigInt(unsigned long long n = 0){
        do{
            digits.push_back(n % 10 + '0');
            n/= 10;
        }
        while(n != 0);
    };

    BigInt() : BigInt(0){

    }

    BigInt(string &s){
        for(char c : s){
            if(!isdigit(c)) {
                 throw("Not valid");
            }
        }
        digits = s;
    };

    BigInt(vector<int> v){
        int n = v.size();
        int acc = 0;
        for(int i = n - 1; i >= 0; i--){
            int t = (acc + v[i]);
            digits = string(1, (char)(t%10 + '0')) + digits;
            acc = t / 10;
        }
        while(acc > 0){
            digits = string(1, (char)((acc)%10 + '0')) + digits;
            acc /= 10;
        }
    };
    BigInt(BigInt &d){
        digits = d.digits;
    };
   
    friend BigInt operator + (BigInt a, BigInt b){
        
        int n = a.digits.size();
        int m = b.digits.size();
        int k = max(n, m);
        vector<int> v(k, 0);
        m--, n--;
        while(n >= 0 || m >= 0){
            int x = 0, y = 0;
            if(n >= 0) x = a.digits[n] - '0';
            if(m >= 0) y = b.digits[m] - '0';
            int pos = max(n, m);

            v[pos] = x + y;
            n--; m--;
        }
        
        int acc = 0;
        for(int i = k - 1; i >= 0; i--){
            int t = v[i] + acc;
            v[i] = t % 10;
            acc = t / 10;
        }

        

        if(acc != 0){
            v.insert(v.begin(), acc);
        }
        string temp = "";
        for(int i : v){
            temp += (char)(i + '0');
        }
        
        BigInt res(temp);

        return res;
    }

    vector<int> GetNumberList(){
        vector<int> temp;
        for(char c : digits){
            temp.push_back((char)(c - '0'));
        }
        return temp;
    }

    // multiply
    friend BigInt operator * (BigInt a, BigInt b){
        auto x = a.GetNumberList();
        BigInt ans(0);
        auto y = b.GetNumberList();
        
        int n = x.size(), m = y.size();
        for(int i = n - 1; i >= 0; i--){
            vector<int> multiplyInterate(m , 0);
            for(int j = m - 1; j >= 0; j--){
                int k = y[j] * x[i];
                multiplyInterate[j] = k;
            }
            
            vector<int> zeros(n - 1 - i, 0);
            multiplyInterate.insert(multiplyInterate.end(), zeros.begin(), zeros.end());
            BigInt temp(multiplyInterate);
            ans = ans + temp;
            
        }
        
        return ans;
    }

    friend ostream &operator<<(ostream &out, BigInt &d){
        out << d.digits;
        return out;
    };
    friend istream &operator>>(istream &in, BigInt &d){
        in >> d.digits;
        return in;
    };

};



int main()
{
    BigInt first(999);
    first = first * first;
    cout << first;
    // cout << endl;
    // cout << (999 * 999);
}