#include <iostream>
#include <fstream>
#include <regex>
#include <set>
#include <string>
using namespace std;

// syntax analyzer
bool hasSyntaxErrors(const string& code) {
    int parentheses = 0, braces = 0;
    for (char c : code) {
        if (c == '(') parentheses++;
        else if (c == ')') parentheses--;
        else if (c == '{') braces++;
        else if (c == '}') braces--;
        if (parentheses < 0 || braces < 0) {
            return true;
        }
    }
    return (parentheses != 0 || braces != 0);
}


// Semantic analyzer
void executeForLoop(const smatch& match, string& output) {
    string loopVar = match[2];
    int start = stoi(match[3]);
    string conditionVar = match[4];
    string conditionOperator = match[5];
    int end = stoi(match[6]);
    string update = match[7];

    output += "Executing for loop:\n";
    int current = start;

    while ((conditionOperator == "<" && current < end) ||
           (conditionOperator == "<=" && current <= end) ||
           (conditionOperator == ">" && current > end) ||
           (conditionOperator == ">=" && current >= end)) {
        output += loopVar + " = " + to_string(current) + "\n";

        if (update == (loopVar + "++")) current++;
        else if (update == (loopVar + "--")) current--;
        else if (update.find("+=") != string::npos) current += stoi(update.substr(update.find("=") + 1));
        else if (update.find("-=") != string::npos) current -= stoi(update.substr(update.find("=") + 1));
    }

    output += "\n";
}

// Semantic analyzer
void executeWhileLoop(const smatch& match, string& output) {
    string condition = match[1];
    regex varRegex("(\\w+)\\s*([<>=!]+)\\s*(-?\\d+)");
    smatch condMatch;

    if (regex_search(condition, condMatch, varRegex)) {
        string loopVar = condMatch[1];
        string conditionOperator = condMatch[2];
        int end = stoi(condMatch[3]);
        int current = 0;

        output += "Executing while loop:\n";

        while ((conditionOperator == "<" && current < end) ||
               (conditionOperator == "<=" && current <= end) ||
               (conditionOperator == ">" && current > end) ||
               (conditionOperator == ">=" && current >= end)) {
            output += loopVar + " = " + to_string(current) + "\n";
            current++;
        }

        output += "\n";
    }
}

// Semantic analyzer
void executeDoWhileLoop(const smatch& match, string& output) {
    string condition = match[1];
    regex varRegex("(\\w+)\\s*([<>=!]+)\\s*(-?\\d+)");
    smatch condMatch;

    if (regex_search(condition, condMatch, varRegex)) {
        string loopVar = condMatch[1];
        string conditionOperator = condMatch[2];
        int end = stoi(condMatch[3]);
        int current = 0;

        output += "Executing do while loop:\n";

        do {
            output += loopVar + " = " + to_string(current) + "\n";
            current++;
        } while ((conditionOperator == "<" && current < end) ||
                 (conditionOperator == "<=" && current <= end) ||
                 (conditionOperator == ">" && current > end) ||
                 (conditionOperator == ">=" && current >= end));

        output += "\n";
    }
}

// Lexical analyzer
void executeCode(string code) {
    regex forRegex("for\\s*\\((int\\s+)?(\\w+)\\s*=\\s*(-?\\d+);\\s*(\\w+)\\s*([<>=!]+)\\s*(-?\\d+);\\s*(\\w+\\+\\+|\\w+--|\\w+\\s*[+-]=\\s*\\d+)\\)");
    regex doWhileRegex("do\\s*\\{[^}]*\\}\\s*while\\s*\\(([^)]*)\\);");
    regex whileRegex("\\bwhile\\s*\\(([^)]*)\\)");

    smatch match;
    string output;


    for (sregex_iterator it(code.begin(), code.end(), forRegex), end; it != end; ++it) {
        executeForLoop(*it, output);
    }


    while (regex_search(code, match, doWhileRegex)) {
        executeDoWhileLoop(match, output);
        code = regex_replace(code, doWhileRegex, "");
    }


    while (regex_search(code, match, whileRegex)) {
        executeWhileLoop(match, output);
        code = regex_replace(code, whileRegex, "", regex_constants::format_first_only);
    }

    if (output.empty()) {
        cout << "No valid loops detected or no output generated.\n";
    } else {
        cout << output;
    }
}



void analyzeCode(const string& code) {
    cout << "Analyzing the code...\n";

    if (hasSyntaxErrors(code)) {
        cout << "Syntax check failed: Mismatched parentheses or braces.\n";
        return;
    }

    cout << "Syntax check passed.\n";
    executeCode(code);
}


int main() {
    string fileName;
    cout << "Enter the file name containing your code: ";
    cin >> fileName;

    ifstream file(fileName);
    if (!file.is_open()) {
        cerr << "Error: Could not open the file." << endl;
        return 1;
    }

    string code, line;
    while (getline(file, line)) {
        code += line + "\n";
    }
    file.close();

    analyzeCode(code);

    return 0;
}

