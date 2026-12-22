// *************
// Program: main.cpp
// Course: CCP6114 Programming Fundamentals
// Lecture Class: TC2L
// Tutorial Class: TT5L
// Trimester: 2630
// Member_1: ID | NAME | EMAIL | PHONE
// Member_2: ID | NAME | EMAIL | PHONE
// Member_3: ID | NAME | EMAIL | PHONE
// Member_4: ID | NAME | EMAIL | PHONE
// *************
// Task Distribution
// Member 1: File I/O & Statement Reader
// Member 2: Marksheet Struct & Storage (CREATE/INSERT)
// Member 3: Dual Output Formatting (PRINT) & Error Handling
// Member 4: Documentation, Diagrams & Test Samples
// *************

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

// Represents a single column definition (name + type: "str" or "int")
struct Column {
    string name;
    string type;
};

// Represents one marksheet (max 10 columns)
struct Marksheet {
    string name;
    vector<Column> columns;
    vector<vector<string>> rows; // Each row stores values as strings for CSV output
};

// Trim leading and trailing whitespace
string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

// Remove surrounding double quotes if present
string stripQuotes(string s) {
    s = trim(s);
    if (s.size() >= 2 && s.front() == '"' && s.back() == '"') {
        return s.substr(1, s.size() - 2);
    }
    return s;
}

// Split a string by comma (basic CSV/list splitter)
vector<string> splitByComma(const string& s) {
    vector<string> parts;
    string current;
    bool inQuotes = false;

    for (char ch : s) {
        if (ch == '"') {
            inQuotes = !inQuotes;
            current += ch;
        } else if (ch == ',' && !inQuotes) {
            string item = trim(current);
            if (!item.empty()) parts.push_back(item);
            current.clear();
        } else {
            current += ch;
        }
    }
    string last = trim(current);
    if (!last.empty()) parts.push_back(last);
    return parts;
}

// Simple integer check for "int" column validation
bool isValidInt(const string& s) {
    if (s.empty()) return false;
    size_t i = 0;
    if (s[0] == '-' || s[0] == '+') {
        if (s.size() == 1) return false;
        i = 1;
    }
    for (; i < s.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(s[i]))) return false;
    }
    return true;
}

int main() {
    const string inputFile = "fileInput.ms";
    ifstream in(inputFile);
    if (!in.is_open()) {
        cerr << "Error: Could not open input file '" << inputFile << "'." << endl;
        return 1;
    }

    // Read full file and split statements by ';'
    stringstream buffer;
    buffer << in.rdbuf();
    in.close();
    string content = buffer.str();

    ofstream out;
    string outputFile;
    Marksheet sheet;
    bool hasSheet = false;

    size_t pos = 0;
    while (pos < content.size()) {
        size_t semi = content.find(';', pos);
        if (semi == string::npos) break;

        string stmt = trim(content.substr(pos, semi - pos));
        pos = semi + 1;
        if (stmt.empty()) continue;

        // Echo statement to screen
        cout << "> " << stmt << ";" << endl;

        // 1. CREATE FILE <filename>;
        if (stmt.rfind("CREATE FILE ", 0) == 0) {
            outputFile = trim(stmt.substr(12));
            out.open(outputFile);
            if (!out.is_open()) {
                cerr << "Error: Could not create output file '" << outputFile << "'." << endl;
                return 1;
            }
        }
        // 2. MARKBOOKS;
        else if (stmt == "MARKBOOKS") {
            cout << "C:\\markbooks\\" << inputFile << endl;
        }
        // 3. CREATE MARKSHEET <name>({ ... });
        else if (stmt.rfind("CREATE MARKSHEET ", 0) == 0) {
            size_t openParen = stmt.find('(');
            size_t openBrace = stmt.find('{');
            size_t closeBrace = stmt.rfind('}');
            if (openParen == string::npos || openBrace == string::npos || closeBrace == string::npos) {
                cerr << "Error: Invalid CREATE MARKSHEET syntax." << endl;
                continue;
            }

            sheet = Marksheet();
            sheet.name = trim(stmt.substr(17, openParen - 17));
            string body = stmt.substr(openBrace + 1, closeBrace - openBrace - 1);
            vector<string> entries = splitByComma(body);

            if (entries.size() > 10) {
                cerr << "Error: Maximum of 10 columns allowed." << endl;
                continue;
            }

            for (const string& entry : entries) {
                size_t colon = entry.find(':');
                if (colon == string::npos) continue;
                Column col;
                col.name = stripQuotes(entry.substr(0, colon));
                col.type = stripQuotes(entry.substr(colon + 1));
                sheet.columns.push_back(col);
            }
            hasSheet = true;
        }
        // 4. MARKSHEETS;
        else if (stmt == "MARKSHEETS") {
            if (hasSheet) {
                cout << sheet.name << endl;
            } else {
                cout << "No marksheet created." << endl;
            }
        }
        // 5. INSERT INTO <name> LOC <n> SET [...];
        else if (stmt.rfind("INSERT INTO ", 0) == 0) {
            if (!hasSheet) {
                cerr << "Error: No marksheet exists." << endl;
                continue;
            }
            size_t openBracket = stmt.find('[');
            size_t closeBracket = stmt.rfind(']');
            if (openBracket == string::npos || closeBracket == string::npos) {
                cerr << "Error: Invalid INSERT syntax." << endl;
                continue;
            }

            string valuesStr = stmt.substr(openBracket + 1, closeBracket - openBracket - 1);
            vector<string> rawValues = splitByComma(valuesStr);

            if (rawValues.size() != sheet.columns.size()) {
                cerr << "Error: Column count mismatch on INSERT." << endl;
                continue;
            }

            vector<string> row;
            bool valid = true;
            for (size_t i = 0; i < rawValues.size(); ++i) {
                string val = stripQuotes(rawValues[i]);
                if (sheet.columns[i].type == "int" && !isValidInt(val)) {
                    cerr << "Error: Expected int for column '" << sheet.columns[i].name
                         << "', got '" << val << "'." << endl;
                    valid = false;
                    break;
                }
                row.push_back(val);
            }

            if (valid) {
                sheet.rows.push_back(row);
            }
        }
        // 6. PRINT <name>;
        else if (stmt.rfind("PRINT ", 0) == 0) {
            if (!hasSheet) {
                cerr << "Error: No marksheet to print." << endl;
                continue;
            }

            // --- Screen output (with column letters -,A,B,... and row numbers 0,1,2,...) ---
            cout << "-";
            for (size_t c = 0; c < sheet.columns.size(); ++c) {
                cout << "," << static_cast<char>('A' + c);
            }
            cout << endl;

            cout << "0";
            for (size_t c = 0; c < sheet.columns.size(); ++c) {
                cout << "," << sheet.columns[c].name;
            }
            cout << endl;

            for (size_t r = 0; r < sheet.rows.size(); ++r) {
                cout << (r + 1);
                for (size_t c = 0; c < sheet.rows[r].size(); ++c) {
                    cout << "," << sheet.rows[r][c];
                }
                cout << endl;
            }

            // --- File output (NO column letters, NO row numbers) ---
            if (out.is_open()) {
                out << "> PRINT " << sheet.name << ";" << endl;
                for (size_t c = 0; c < sheet.columns.size(); ++c) {
                    if (c > 0) out << ",";
                    out << sheet.columns[c].name;
                }
                out << endl;

                for (const auto& row : sheet.rows) {
                    for (size_t c = 0; c < row.size(); ++c) {
                        if (c > 0) out << ",";
                        out << row[c];
                    }
                    out << endl;
                }
            }
        }
        else {
            cerr << "Error: Unknown statement '" << stmt << "'" << endl;
        }
    }

    if (out.is_open()) out.close();
    return 0;
}
