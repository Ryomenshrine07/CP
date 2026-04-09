#include <bits/stdc++.h>
using namespace std;

bool isBullet(const string &w) {
    if (w == "*" || w == "-") return true;
    if (w.size() >= 2) {
        if ((w.back() == '.' || w.back() == ')') && all_of(w.begin(), w.end()-1, ::isdigit))
            return true;
    }
    return false;
}

bool isEmail(const string &w) {
    return w.find('@') != string::npos;
}

bool isURL(const string &w) {
    return (w.size() >= 7 && (w.substr(0,7) == "http://" || (w.size() >= 8 && w.substr(0,8) == "https://")));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N; cin >> N;
    cin.ignore();

    vector<string> rawLines(N);
    for (int i = 0; i < N; i++) {
        getline(cin, rawLines[i]);
    }

    string cmd; 
    getline(cin, cmd);

    int w_default = 75;
    int w_even = -1, w_odd = -1;
    bool hyphen = false;

    istringstream iss(cmd);
    vector<string> tokens;
    string t;
    while (iss >> t) tokens.push_back(t);

    for (int i = 0; i < (int)tokens.size(); i++) {
        if (tokens[i] == "h") hyphen = true;
        else if (tokens[i] == "-w") {
            if (i+1 < (int)tokens.size() && isdigit(tokens[i+1][0])) {
                w_default = stoi(tokens[i+1]);
                i++;
            }
        } else if (tokens[i] == "-w-e") {
            if (i+1 < (int)tokens.size()) {
                w_even = stoi(tokens[i+1]);
                i++;
            }
        } else if (tokens[i] == "-w-o") {
            if (i+1 < (int)tokens.size()) {
                w_odd = stoi(tokens[i+1]);
                i++;
            }
        }
    }
    if (w_even == -1) w_even = 75;
    if (w_odd == -1) w_odd = 75;

    vector<vector<string>> paragraphs;
    vector<string> para;
    for (auto &line : rawLines) {
        string s = line;
        // trim spaces
        while (!s.empty() && isspace(s.back())) s.pop_back();
        int start = 0;
        while (start < (int)s.size() && isspace(s[start])) start++;
        s = s.substr(start);

        if (s.empty()) {
            if (!para.empty()) {
                paragraphs.push_back(para);
                para.clear();
            }
        } else {
            para.push_back(s);
        }
    }
    if (!para.empty()) paragraphs.push_back(para);

    auto splitWords = [](const vector<string> &lines) {
        vector<string> words;
        for (auto &line : lines) {
            istringstream iss(line);
            string w;
            while (iss >> w) words.push_back(w);
        }
        return words;
    };

    vector<string> outputLines;
int lineIndex = 0;

for (int pi = 0; pi < (int)paragraphs.size(); pi++) {
    vector<string> words = splitWords(paragraphs[pi]);
    int pos = 0;
    string curLine = "";
    int curLen = 0;

    auto getWidth = [&](int idx) {
        // For this problem, use default width for all lines except if explicitly set.
        return w_default;
    };

    while (pos < (int)words.size()) {
        int width = getWidth(lineIndex);

        if (isBullet(words[pos])) {
            if (!curLine.empty()) {
                outputLines.push_back(curLine);
                lineIndex++;
                curLine = "";
                curLen = 0;
                width = getWidth(lineIndex);
            }
            string bullet = words[pos]; pos++;
            string bulletLine = bullet + " ";
            int bulletLen = (int)bulletLine.size();
            while (pos < (int)words.size() && !isBullet(words[pos])) {
                string w = words[pos]; int wlen = (int)w.size();
                if (bulletLen + wlen + (bulletLen > 0 ? 1 : 0) <= width) {
                    if (bulletLine.back() != ' ') bulletLine += " ";
                    bulletLine += w; bulletLen = (int)bulletLine.size(); pos++;
                } else {
                    break;
                }
            }
            outputLines.push_back(bulletLine);
            lineIndex++; curLine = ""; curLen = 0; continue;
        }

        string w = words[pos];
        int wlen = (int)w.size();
        int spaceNeeded = (curLine.empty() ? 0 : 1) + wlen;
        bool wordIsEmailOrURL = isEmail(w) || isURL(w);

        if (curLine.empty()) {
            if (wlen <= width) {
                curLine = w; curLen = wlen; pos++;
            } else {
                if (wordIsEmailOrURL) {
                    curLine = w; curLen = wlen; pos++;
                } else if (hyphen) {
                    int fitLen = width - 1;
                    if (fitLen <= 0) fitLen = 1;
                    string part1 = w.substr(0, fitLen) + "-";
                    string part2 = w.substr(fitLen);
                    curLine = part1; curLen = (int)curLine.size();
                    words[pos] = part2;
                    pos++;
                } else {
                    curLine = w; curLen = wlen; pos++;
                }
            }
        } else {
            if (spaceNeeded <= width) {
                curLine += " " + w;
                curLen += spaceNeeded;
                pos++;
            } else {
                if (wordIsEmailOrURL) {
                    outputLines.push_back(curLine);
                    lineIndex++;
                    curLine = "";
                    curLen = 0;
                } else if (hyphen && wlen > width) {
                    outputLines.push_back(curLine);
                    lineIndex++;
                    curLine = "";
                    curLen = 0;
                    int width2 = getWidth(lineIndex);
                    int fitLen = width2 - 1;
                    if (fitLen <= 0) fitLen = 1;
                    string part1 = w.substr(0, fitLen) + "-";
                    string part2 = w.substr(fitLen);
                    curLine = part1; curLen = (int)curLine.size();
                    words[pos] = part2;
                    pos++;
                } else if (hyphen && wlen <= width) {
                    outputLines.push_back(curLine);
                    lineIndex++;
                    curLine = w;
                    curLen = wlen; pos++;
                } else {
                    outputLines.push_back(curLine);
                    lineIndex++;
                    curLine = ""; curLen = 0;
                }
            }
        }
    }

    if (!curLine.empty()) {
        outputLines.push_back(curLine);
        lineIndex++;
    }
    if (pi != (int)paragraphs.size() - 1) {
        outputLines.push_back(""); // paragraph break
    }
}

    // --- Improved Print Section ---
    int last_nonblank = outputLines.size() - 1;
    while (last_nonblank >= 0 && outputLines[last_nonblank].empty()) last_nonblank--;
    for (int i = 0; i <= last_nonblank; ++i) {
        if (i > 0 && outputLines[i].empty() && outputLines[i-1].empty()) continue;
        string &line = outputLines[i];
        while (!line.empty() && line.back() == ' ') line.pop_back();
        cout << line << "\n";
    }

    return 0;
}