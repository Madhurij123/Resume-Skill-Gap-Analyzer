#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cstdlib>
#include <cctype>

using namespace std;

class Resume {
public:
    string name, role;
    vector<string> skills;
    vector<string> missingSkills;
    string suggestion = "";

    int projects = 0;
    int experience = 0;

    int eduEnd = 0, internEnd = 0, jobStart = 0;
    int gap = 0;

    // Extract number
    int extractNumber(string line) {
        string num = "";
        for (char c : line) {
            if (isdigit(c)) num += c;
        }
        return num.empty() ? 0 : stoi(num);
    }

    // Check duplicate skill
    bool skillExists(string s) {
        for (string x : skills)
            if (x == s) return true;
        return false;
    }

    void readResume(string filename) {

        string cmd = "python -c \"import docx2txt; print(docx2txt.process('" 
                     + filename + "'))\" > temp.txt";

        system(cmd.c_str());

        ifstream file("temp.txt");

        if (!file) {
            cout << "Error opening file\n";
            return;
        }

        string line;
        bool nameFound = false;

        while (getline(file, line)) {

            if (line.empty()) continue;

            if (!nameFound) {
                name = line;
                nameFound = true;
                continue;
            }

            if (line.find("Role") != string::npos)
                role = line.substr(line.find(":") + 1);

            if (line.find("C++") != string::npos && !skillExists("C++")) skills.push_back("C++");
            if (line.find("Python") != string::npos && !skillExists("Python")) skills.push_back("Python");
            if (line.find("SQL") != string::npos && !skillExists("SQL")) skills.push_back("SQL");
            if (line.find("Git") != string::npos && !skillExists("Git")) skills.push_back("Git");

            if (line.find("Projects") != string::npos)
                projects = extractNumber(line);

            if (line.find("Experience") != string::npos)
                experience = extractNumber(line);

            if (line.find("Education End") != string::npos)
                eduEnd = extractNumber(line);

            if (line.find("Internship End") != string::npos)
                internEnd = extractNumber(line);

            if (line.find("Job Start") != string::npos)
                jobStart = extractNumber(line);
        }

        file.close();
        remove("temp.txt");
    }

    void calculateGap() {
        int gap1 = internEnd - eduEnd;
        int gap2 = jobStart - internEnd;

        gap = (gap1 > 0 ? gap1 : 0) + (gap2 > 0 ? gap2 : 0);
    }

    void analyze() {

        vector<string> required = {"C++", "Python", "SQL", "Git"};

        // Find missing skills
        for (string r : required) {
            bool found = false;
            for (string s : skills) {
                if (s == r) {
                    found = true;
                    break;
                }
            }
            if (!found)
                missingSkills.push_back(r);
        }

        // Suggestions
        if (!missingSkills.empty()) {
            suggestion += "Learn: ";
            for (string m : missingSkills)
                suggestion += m + " ";
        }

        if (projects < 2)
            suggestion += "| Do more projects ";

        if (gap > 1)
            suggestion += "| Explain career gap ";

        if (experience == 0)
            suggestion += "| Gain practical experience ";

        if (suggestion == "")
            suggestion = "Profile looks strong";
    }

    void display() {
        cout << "\n-----------------------------\n";
        cout << "Name        : " << name << endl;
        cout << "Role        : " << role << endl;
        cout << "Projects    : " << projects << endl;
        cout << "Experience  : " << experience << " years\n";
        cout << "Gap         : " << gap << " years\n";

        cout << "Skills      : ";
        for (string s : skills)
            cout << s << " ";

        cout << "\nMissing     : ";
        if (missingSkills.empty())
            cout << "None";
        else
            for (string m : missingSkills)
                cout << m << " ";

        cout << "\nSuggestion  : " << suggestion;

        cout << "\n-----------------------------\n";
    }
};

int main() {

    int n;
    cout << "Enter number of resumes: ";
    cin >> n;

    for (int i = 0; i < n; i++) {

        string file;
        cout << "Enter file name (.docx): ";
        cin >> file;

        Resume r;
        r.readResume(file);
        r.calculateGap();
        r.analyze();
        r.display();
    }

    return 0;
}
