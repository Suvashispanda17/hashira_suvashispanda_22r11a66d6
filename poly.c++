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
long double findSecretUsingMath(const vector<pair<int, long double>>& points, bool showMathSteps = false) {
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

void solveSecretSharingPuzzle(int puzzleNumber, int totalPieces, int neededPieces, 
                             const map<int, pair<int, string>>& puzzlePieces) {
    cout << "\nPuzzle " << puzzleNumber << endl;
    cout << "Total pieces: " << totalPieces << endl;
    cout << "Pieces needed: " << neededPieces << endl;
    cout << "Polynomial degree: " << (neededPieces - 1) << endl;

    vector<pair<int, long double>> coordinates;

    // Convert all pieces to decimal
    for (const auto& piece : puzzlePieces) {
        int x = piece.first;
        int base = piece.second.first;
        string encodedValue = piece.second.second;

        try {
            long double decimalValue = convertFromBaseToDecimal(encodedValue, base);
            coordinates.push_back({x, decimalValue});
        } catch (const exception& error) {
            continue;
        }
    }

    if (coordinates.size() < neededPieces) {
        cout << "Not enough valid pieces. Needed: " << neededPieces 
             << ", Available: " << coordinates.size() << endl;
        return;
    }

    vector<pair<int, long double>> selectedPieces(coordinates.begin(), 
                                                  coordinates.begin() + neededPieces);

    long double secretValue = findSecretUsingMath(selectedPieces, false);

    long long finalSecret = (long long)round(secretValue);
    cout << "Recovered secret: " << finalSecret << endl;

    // Verify with different combinations
    bool allResultsMatch = true;
    long long firstResult = finalSecret;

    int maxTests = min(4, (int)coordinates.size() - neededPieces + 1);
    for (int start = 0; start < maxTests; start++) {
        vector<pair<int, long double>> testPieces(coordinates.begin() + start, 
                                                  coordinates.begin() + start + neededPieces);
        long double testSecret = findSecretUsingMath(testPieces, false);
        long long testResult = (long long)round(testSecret);

        if (testResult != firstResult) {
            allResultsMatch = false;
        }
    }

    if (allResultsMatch) {
        cout << "Verification passed. Final secret: " << finalSecret << endl;
    } else {
        cout << "Verification failed. Possible secret: " << finalSecret << endl;
    }
}

int main() {
    // Puzzle 1
    map<int, pair<int, string>> puzzle1Data = {
        {1, {10, "4"}},
        {2, {2, "111"}},
        {3, {10, "12"}},
        {6, {4, "213"}}
    };

    // Puzzle 2
    map<int, pair<int, string>> puzzle2Data = {
        {1, {6, "13444211440455345511"}},
        {2, {15, "aed7015a346d635"}},
        {3, {15, "6aeeb69631c227c"}},
        {4, {16, "e1b5e05623d881f"}},
        {5, {8, "316034514573652620673"}},
        {6, {3, "2122212201122002221120200210011020220200"}},
        {7, {3, "20120221122211000100210021102001201112121"}},
        {8, {6, "20220554335330240002224253"}},
        {9, {12, "45153788322a1255483"}},
        {10, {7, "1101613130313526312514143"}}
    };

    cout << "Select puzzle to solve:" << endl;
    cout << "1 - Simple puzzle (4 pieces, need 3)" << endl;
    cout << "2 - Complex puzzle (10 pieces, need 7)" << endl;
    cout << "3 - Solve both" << endl;
    cout << "Enter choice: ";

    int choice;
    cin >> choice;

    switch(choice) {
        case 1:
            solveSecretSharingPuzzle(1, 4, 3, puzzle1Data);
            break;
        case 2:
            solveSecretSharingPuzzle(2, 10, 7, puzzle2Data);
            break;
        case 3:
        default:
            solveSecretSharingPuzzle(1, 4, 3, puzzle1Data);
            solveSecretSharingPuzzle(2, 10, 7, puzzle2Data);
            break;
    }

    return 0;
}
