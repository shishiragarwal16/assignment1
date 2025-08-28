#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "json.hpp"
using json= nlohmann::json;
using namespace std;

int baseToDecimal(const string& value, int base) {
    int result = 0, power = 1;
    for (int i = value.size() - 1; i >= 0; --i) {
        int digit;
        if (value[i] >= '0' && value[i] <= '9') digit = value[i] - '0';
        else if (value[i] >= 'A' && value[i] <= 'Z') digit = value[i] - 'A' + 10;
        else if (value[i] >= 'a' && value[i] <= 'z') digit = value[i] - 'a' + 10;
        else throw runtime_error("Invalid character in value");
        result += digit * power;
        power *= base;
    }
    return result;
}

// Lagrange interpolation
double lagrangeInterpolation(const vector<double>& x, const vector<double>& y, double X) {
    int n = x.size();
    double result = 0.0;
    for (int i = 0; i < n; ++i) {
        double term = y[i];
        for (int j = 0; j < n; ++j) {
            if (i != j)
                term *= (X - x[j]) / (x[i] - x[j]);
        }
        result += term;
    }
    return result;
}

int main(){
    ifstream file ("testcases.json");

    json j;
    file>>j;

    int n=j["keys"]["n"];
    int k=j["keys"]["k"];

    vector <double> x,y;

    int index=0;

    for (auto& element:j.items()){
        string key= element.key();
        if (key=="keys") continue;
        double xi= index+1;
        int base= stoi(element.value()["base"].get<string>());
        string value = element.value()["value"].get<string>();
        x.push_back(xi);
        y.push_back(baseToDecimal(value, base));
        index++;
    }

    double xval;
    cin>>xval;

    vector<double> x_subset(x.begin(), x.begin() + k);
    vector<double> y_subset(y.begin(), y.begin() + k);

    double f_x = lagrangeInterpolation(x_subset, y_subset, xval);
    cout << "f(" << xval << ") = " << f_x << endl;

    double c = f_x;
    cout << "c = " << c << endl;

    cout<<"hELLPO";
    return 0;



    

}