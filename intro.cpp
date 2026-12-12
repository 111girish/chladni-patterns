#include <iostream>
#include <vector>
#include <cmath>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
using namespace std;

// ---- Settings: change these in ONE place only ----
const double K = 3.0;        // Hz per unit of sqrt(n^2 + m^2)
const int MAX_MODE = 25;     // largest mode number the 100x50 grid can draw clearly
const double MIN_FREQ = K;   // the lowest mode (n=0, m=1) sits at exactly K Hz
const double MAX_FREQ = 100.0;
const int WIDTH = 100;
const int HEIGHT = 50;

struct modes {
  double frequency;
  int n;
  int m;
};

// One entry per valid pair (n < m, n >= 0, m from 1 to maxMode).
vector<modes> createModeTable(int maxMode, double k) {
  vector<modes> val;
  for (int i = 1; i <= maxMode; i++) {
    for (int j = 0; j < i; j++) {
      modes temp;
      temp.frequency = k * sqrt(i * i + j * j);
      temp.m = i;
      temp.n = j;
      val.push_back(temp);
    }
  }
  return val;
}

// Turns the typed text into a number, or throws a message the user can understand.
double parseFrequency(const string& line) {
  size_t used = 0;
  double value = 0.0;
  try {
    value = stod(line, &used);
  } catch (const invalid_argument&) {
    throw invalid_argument("Please enter a number, for example 11 or 42.5");
  } catch (const out_of_range&) {
    throw invalid_argument("That number is out of range");
  }
  // Anything left over after the number (other than spaces) means the input was not just a number.
  if (line.find_first_not_of(" \t\r\n", used) != string::npos) {
    throw invalid_argument("Please enter only a number, with no extra text");
  }
  return value;
}

// Checks the allowed range. Written so that NaN cannot slip through.
void validateFrequency(double freq) {
  if (isnan(freq)) {
    throw invalid_argument("That is not a usable number");
  }
  ostringstream msg;
  if (freq < MIN_FREQ) {
    msg << "Frequency is too low. The minimum is " << MIN_FREQ << " Hz.";
    throw invalid_argument(msg.str());
  }
  if (freq > MAX_FREQ) {
    msg << "Frequency is too high. The maximum is " << MAX_FREQ << " Hz.";
    throw invalid_argument(msg.str());
  }
}

// Linear search for the nearest mode. On an exact tie, the first entry in the table wins.
modes getStruct(const vector<modes>& vec, double freq) {
  if (vec.empty()) {
    throw runtime_error("The mode table is empty");
  }
  double bestDistance = numeric_limits<double>::infinity();
  modes best{0, 0, 0};
  for (const auto& entry : vec) {
    double distance = fabs(freq - entry.frequency);
    if (distance < bestDistance) {
      bestDistance = distance;
      best = entry;
    }
  }
  return best;
}

double chladni_formula(double x, double y, int n, int m) {
  const double pi = 3.14159265358979;
  double value = cos(m * pi * x) * cos(n * pi * y) - cos(n * pi * x) * cos(m * pi * y);
  return value;
}

vector<vector<int>> getSigns(int width, int height, int n, int m) {
  vector<vector<int>> signs(height, vector<int>(width));
  for (size_t i = 0; i < signs.size(); i++) {
    for (size_t j = 0; j < signs[0].size(); j++) {
      double x = (double)j / (width - 1);
      double y = (double)i / (height - 1);
      double value = chladni_formula(x, y, n, m);
      if (value >= 0) {
        signs[i][j] = 1;
      } else {
        signs[i][j] = -1;
      }
    }
  }
  return signs;
}

void printGraph(const vector<vector<int>>& signs) {
  for (size_t i = 0; i < signs.size(); i++) {
    for (size_t j = 0; j < signs[0].size(); j++) {
      if ((i + 1 < signs.size() && signs[i + 1][j] != signs[i][j]) ||
          (j + 1 < signs[0].size() && signs[i][j + 1] != signs[i][j])) {
        cout << "#";
      } else {
        cout << " ";
      }
    }
    cout << endl;
  }
}

int main() {
  try {
    vector<modes> table = createModeTable(MAX_MODE, K);

    cout << "Enter a frequency in Hz (" << MIN_FREQ << " to " << MAX_FREQ << "): ";
    string line;
    if (!getline(cin, line)) {
      throw runtime_error("No input received");
    }

    double freq = parseFrequency(line);
    validateFrequency(freq);

    modes nearest = getStruct(table, freq);
    vector<vector<int>> signs = getSigns(WIDTH, HEIGHT, nearest.n, nearest.m);
    printGraph(signs);
    cout << "Nearest mode: n=" << nearest.n << ", m=" << nearest.m
          << " at " << nearest.frequency << " Hz" << endl;
    return 0;
  } catch (const exception& e) {
    cerr << "Error: " << e.what() << endl;
    return 1;
  }
}
