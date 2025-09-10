#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <cmath>
#include <iomanip>
#include <algorithm>

using namespace std;

// Convert numbers from any base to decimal
long double convertFromBaseToDecimal(const string& number, int base) {
    long double result = 0;
    long double multiplier = 1;

    for (int i = number.length() - 1; i >= 0; i--) {
        char digit = number[i];
        int digitValue;

        if (digit >= '0' && digit <= '9') {
            digitValue = digit - '0';
        } else if (digit >= 'A' && digit <= 'Z') {
            digitValue = digit - 'A' + 10;
        } else if (digit >= 'a' && digit <= 'z') {
            digitValue = digit - 'a' + 10;
        } else {
            throw invalid_argument("Invalid character in number.");
        }

        if (digitValue >= base) {
            throw invalid_argument("Digit is too large for the given base.");
        }

        result += digitValue * multiplier;
        multiplier *= base;
    }

    return result;
}

// Reconstruct secret using Lagrange interpolation
long double findSecretUsingMath(const vector<pair<int, long double>>& points) {
    long double secret = 0;
    int numPoints = points.size();

    for (int i = 0; i < numPoints; i++) {
        long double contribution = points[i].second;

        long double numerator = 1;
        long double denominator = 1;

        for (int j = 0; j < numPoints; j++) {
            if (i != j) {
                numerator *= (0 - points[j].first);
                denominator *= (points[i].first - points[j].first);
            }
        }

        contribution *= (numerator / denominator);
        secret += contribution;
    }

    return secret;
}

int main() {
    int totalPieces, neededPieces;
    cout << "Enter total number of pieces: ";
    cin >> totalPieces;
    cout << "Enter number of pieces needed to recover secret: ";
    cin >> neededPieces;

    map<int, pair<int, string>> puzzleData;

    cout << "Enter each piece as: x base value" << endl;
    cout << "(Example: 2 16 1A for x=2, base=16, value=1A)" << endl;

    for (int i = 0; i < totalPieces; i++) {
        int x, base;
        string value;
        cin >> x >> base >> value;
        puzzleData[x] = {base, value};
    }

    vector<pair<int, long double>> coordinates;

    // Convert all pieces
    for (const auto& piece : puzzleData) {
        int x = piece.first;
        int base = piece.second.first;
        string encodedValue = piece.second.second;

        try {
            long double decimalValue = convertFromBaseToDecimal(encodedValue, base);
            coordinates.push_back({x, decimalValue});
        } catch (const exception& error) {
            cerr << "Error in piece x=" << x << ": " << error.what() << endl;
        }
    }

    if (coordinates.size() < neededPieces) {
        cout << "Not enough valid pieces to recover secret." << endl;
        return 0;
    }

    vector<pair<int, long double>> selectedPieces(coordinates.begin(),  coordinates.begin() + neededPieces);

    long double secretValue = findSecretUsingMath(selectedPieces);
    long long finalSecret = (long long)round(secretValue);

    cout << "Recovered secret: " << finalSecret << endl;

    return 0;
}
