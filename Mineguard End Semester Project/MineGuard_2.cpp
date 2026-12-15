// ===================================================
// Department of Artificial Intelligence AI Batch 2026
// ===================================================

// ============================ ______________
// I am Syed Hussain Ali Hashmi CMS ID: [redacted]
// ============================ ______________
// I am Covering from Module 1 to Module 4
// And all other work will be done by my groupmates.
// =============================================
// Muhammad Huzaifa and Muhhamad Burhan Moeed
// ______________       ______________
// CMS ID: [redacted]       CMS ID: [redacted]
// ______________       ______________
// =============================================

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cmath>
#include <cctype>
using namespace std;

// Named constants hold rules so the instructor can change limits in one place.
const int LOCK_LIMIT = 4, RUN_LIMIT = 6, PASS_MIN = 10, PASS_MAX = 16, USER_MIN = 4, USER_MAX = 10;
// Tag length and employee-number limits used during validation.
const int TAG_LENGTH = 13, EMP_MIN = 1000, EMP_MAX = 8999, CHECK_MOD = 11, SKILLS = 5;
// Calendar and fitness limits; dates use a non-leap year.
const int MONTHS = 12, YEAR_DAYS = 365, MED_DUE = 180, MED_SOON = 151, REST_HOURS = 48;
// Five sections, each with eight gas readings.
const int SECTIONS = 5, SLOTS = 8, SLOT_HOURS = 3, FAIL_LIMIT = 3, CONSEC_LIMIT = 2;
// Methane thresholds used to classify section safety.
const double RESTRICT_LIMIT = 1.0, HIGH_LIMIT = 1.5, CLOSE_LIMIT = 2.5;
const int DAYS[MONTHS]={31,28,31,30,31,30,31,31,30,31,30,31};
const string SKILL[SKILLS]={"Helper","Loader","Driller","Blaster","Foreman"};
const string SECTION[SECTIONS]={"North Gallery","East Drift","Deep Seam","West Panel","Old Works"};

const int JUNCTIONS=6, CAP=4, WALK_MPM_K=40, ESCAPE_LIMIT=30, JUNCTION_DELAY=2;
const int CYL[3]={60,45,20}, OXY_BASE=30, OXY_DEPTH=20;
const int DEPTH_UNIT=100, DEPTH_WEIGHT=3, TON_UNIT=20, UNDO_LIMIT=3;
const int LOG_VIEW_LIMIT = 10;

// Shared helpers
string ask(string prompt); // ask outer var. prompt inner var. we insert iput to inner var/outer var gets output
string upper(string s); // inner variable = s; outer variable = upper
string trim(string s); // inner variable = s; outer variable = trim
int number(string s); // cin >> s;  5; number = 5
int dayNumber(string s);
bool contains(string s, string q);
string names(string s, char from, char to);
void run();
// Module 1
string encode(string s);
bool policy(string p, string u);
bool login(string &user, char &role, string date, int &failedTries);
void userMenu(string user, string date);
bool changePassword(string user, string &encoded);
void updateUser(string user, string password, char role, int attempts);
// Module 2
string parseTagZ(string tag, string *mine, int *employee, char *shift, int *skill, char *check);
void decode();
// Module 3
int load(string*&tags, string*&people, int*&hours, string*&medical);
void save(string *tags, string *people, int *hours, string *medical, int n);
void heading();
void row(string tag, string person, int hours, string medical);
void show(string *tags, string *people, int *hours, string *medical, int n);
void editWorkers(string*&tags, string*&people, int*&hours, string*&medical, int &n);
void resizeWorkers(string*&tags, string*&people, int*&hours, string*&medical, int n, int size,
    int skip);
// Module 4
bool pattern(string s, string p, int i = 0, int j = 0);
void searchWorkers(string *tags, string *people, int *hours, string *medical, int n, string today);
// Module 5
bool loadGas(double gas[][SLOTS]);
string gasStatus(double *readings, int failures);
string sectionStatus(double gas[][SLOTS], int section);
int repair(double *readings, bool *failed);
void gasMonitor();
// Module 6
int elapsed(string medical, string today);
string fitness(int hours, int days);
bool eligible(string status);
void fitnessReport(string *tags, string *people, int *hours, string *medical, int n, string today,
    char shift);


// Modules 7–12 and integration helpers
bool sectionData(string *name,int *depth,int *score,int demand[][SKILLS],int *order);
void demandReport(string *name,int *score,int demand[][SKILLS],int *order);
void escapeSearch(int at,int map[][JUNCTIONS],bool *blocked,bool *visited,string *name,string path,
    int metres,int hops,int &count,double &best,int &bestDistance,string &bestPath);
bool routes(string *name,string *gas,double *minutes,string *description);
void oxyPackR(int size,int left,int total,int need,int *current,int *best,int &minCylinders,
    int &extra);
void oxygen(int need,int *best,int &extra);
void logAction(string date,string user,string action,string detail);
void viewLog();
int chooseWorker(string *tags,int *hours,int *state,int n,int skill,bool standby);
void assignCrew(string *tags,int *hours,string *medical,int n,string date,char shift,int *state,
    int demand[][SKILLS],int *order,string *gas,double *minutes,string *status,int given[][SKILLS]);
void crewOutput(ostream &out,string *name,string *people,string *tags,int *state,int n,
    string *status,string *gas,int demand[][SKILLS],int given[][SKILLS]);
void report(ostream &out,string *name,int *depth,string *gas,double *minutes,string *status,
    int demand[][SKILLS],int given[][SKILLS],string *tags,string *people,int *hours,int *state,
    int n);
void planning(string choice,string user,string date,char shift,string *tags,string *people,
    int *hours,string *medical,int n);
string workerText(string *tags,string *people,int *hours,string *medical,int n);
void rememberChange(string *history, string *owners, int &count, string before, string user);
bool undoChange(string *history, string *owners, int &count, string user, string date);
void showMenu(string user, char role, string date, char shift);
void menu(string user, char role, string today, char shift, string *history, string *owners,
    int &historyCount);

// Read a complete line; EOF exits the program menus.
string ask(string prompt) {

    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

// Convert text to uppercase and return it.
string upper(string s) {

    for (int i = 0; i < (int) s.size(); i++) s[i] = toupper((unsigned char) s[i]);
    return s;
}

// Remove surrounding whitespace and return the cleaned text.
string trim(string s) {

    while (!s.empty() && isspace((unsigned char) s[0])) s.erase(0, 1);
    while (!s.empty() && isspace((unsigned char) s.back())) s.pop_back();
    return s;
}

// Convert nonnegative integer text; return -1 on invalid input.
int number(string s) {

    if (s.empty() || s.size() > 9) return -1;
    int n = 0;
    for (int i = 0; i < (int)s.size(); i++) {

        char c = s[i];
        if (!isdigit((unsigned char) c)) return -1;
        n = n*10 + c - '0';
    }

    return n;
}

// Convert DDMM to a day of year; return -1 for invalid dates.
int dayNumber(string s) {

    if (s.size() != 4 || number(s) < 0) return -1;
    int d = number(s.substr(0, 2)), m = number(s.substr(2, 2));
    if (m < 1 || m > MONTHS || d < 1 || d > DAYS[m - 1]) return -1;
    for (int i = 0; i < m - 1; i++) d += DAYS[i];
    return d;
}

// Return whether q occurs inside s, ignoring case, without find().
bool contains(string s, string q) {

    s = upper(s);
    q = upper(q);
    for (int i = 0; i + (int) q.size() <= (int) s.size(); i++) {

        int j = 0;
        while (j < (int) q.size() && s[i + j] == q[j]) j++;
        if (j == (int) q.size()) return true;
    }

    return false;
}

// Replace a character throughout a name and return the result.
string names(string s, char from, char to) {

    for (int i = 0; i < (int)s.size(); i++) {

        if (s[i] == from) s[i] = to;
    }

    return s;
}

// ==================================================
// MODULE 1: LOGIN AND USER MANAGEMENT
// ==================================================
// M1: encode a password using reversal, case swap and digit complement.
string encode(string password) {

    // Build the encoded password one character at a time.
    string result = "";
    // Start at the last character to reverse the password.
    for (int i = (int) password.size() - 1; i >= 0; i--) {

        char letter = password[i];
        if (islower(letter)) letter = toupper(letter);
        else if (isupper(letter)) letter = tolower(letter);
        // Digits are complemented: 0 becomes 9, 1 becomes 8, and so on.
        else if (isdigit(letter)) letter = '9' - (letter - '0');
        result += letter;
    }

    return result;
}

// M1: return whether a password satisfies all policy rules.
bool policy(string p, string u) {

    if (p.size() < PASS_MIN || p.size() > PASS_MAX || !isalpha(p[0]) || contains(p,
        u)) return false;
    int digits = 0;
    bool special = false;
    for (int i = 0; i < (int) p.size(); i++) {

        char c = p[i];
        if (isspace(c)) return false;
        if (isdigit(c)) digits++;
        if (c == '!' || c == '&' || c == '*' || c == '?') special = true;
        if (i >= 2 && c == p[i - 1] && c == p[i - 2]) return false;
    }

    return digits >= 2 && special;
}

// M1: rewrite one user record, or append a new one.
void updateUser(string user, string password, char role, int attempts) {

    ifstream in("users.txt");
    if (!in) {

        cout << "Missing users.txt\n";
        return;
    }

    string u, p, all;
    char r;
    int a;
    bool found = false;
    while (in >> u >> p >> r >> a) {

        if (u == user) {

            p = password;
            r = role;
            a = attempts;
            found = true;
        }

        all += u + " " + p + " " + r + " " + to_string(a) + "\n";
    }

    in.close();
    if (!found) all += user + " " + password + " " + role + " " + to_string(attempts) + "\n";
    ofstream out("users.txt");
    out << all;
}

// M1: ask for a valid password and return its encoding through a reference.
bool changePassword(string user, string &encoded) {

    while (cin) {

        string p = ask("New password: ");
        if (!cin) return false;
        if (policy(p, user)) {

            encoded = encode(p);
            return true;
        }

        cout << "Password violates policy. Try again.\n";
    }

    return false;
}

// M1: authenticate and return username and role through references.
bool login(string &user, char &role, string date, int &failedTries) {

    while (failedTries < RUN_LIMIT && cin) {

        user = ask("Username (blank to exit): ");
        if (user.empty()) return false;
        string typed = ask("Password: "), u, p;
        char r;
        int a;
        ifstream in("users.txt");
        if (!in) {

            cout << "Missing users.txt\n";
            return false;
        }

        bool found = false;
        while (in >> u >> p >> r >> a) {

            if (u == user) {

                found = true;
                break;
            }

        }

        in.close();
        if (!found) {

            cout << "Unknown user\n";
            failedTries++;
            logAction(date,user,"LOGIN-FAIL","Unknown user");
            continue;
        }

        if (a >= LOCK_LIMIT) {

            cout << "Account locked\n";
            failedTries++;
            logAction(date,user,"LOGIN-FAIL","Account locked");
            continue;
        }

        // Compare the encoded input with the stored password, not plain text.
        if (encode(typed) != p) {

            a++;
            updateUser(u, p, r, a);
            cout << "Wrong password. Attempts left: " << LOCK_LIMIT - a << '\n';
            failedTries++;
            logAction(date,user,"LOGIN-FAIL","Wrong password");
            if (a >= LOCK_LIMIT) {
                cout << "Account locked\n";
                logAction(date,user,"LOCKED","Attempt limit reached");
            }
            continue;
        }

        // A successful login resets the failed-attempt counter.
        updateUser(u, p, r, 0);
        cout << "MineGuard 4.1 " << u << '\n';
        if (!policy(typed, u)) {

            cout << "Password change required\n";
            if (!changePassword(u, p)) return false;
            // A successful login resets the failed-attempt counter.
            updateUser(u, p, r, 0);
            logAction(date,user,"PASSWORD-CHANGE","Password updated");
        }

        role = r;
        return true;
    }

    cout << "Too many failed tries. Closing.\n";
    return false;
}

// M1: officer-only list, add and unlock operations.
void userMenu(string user, string date) {

    string choice = ask("1 List users  2 Add user  3 Unlock user: ");
    ifstream in("users.txt");
    if (!in) {

        cout << "Missing users.txt\n";
        return;
    }

    string u, p;
    char r;
    int a;
    if (choice == "1") {

        while (in >> u >> p >> r >> a) cout << u << ' ' << r << ' ' << a << '\n';
        return;
    }

    if (choice != "2" && choice != "3") return;
    string target = ask("Username: ");
    bool found = false;
    while (in >> u >> p >> r >> a) if (u == target) {

        found = true;
        break;
    }

    in.close();
    if (choice == "3") {

        if (found) {

            // A successful login resets the failed-attempt counter.
            updateUser(u, p, r, 0);
            cout << "Unlocked\n";
            logAction(date,user,"UNLOCK",target);
        }
        else cout << "Unknown user\n";
        return;
    }

    if (found || target.size() < USER_MIN || target.size() > USER_MAX) {

        cout << "Invalid or duplicate username\n";
        return;
    }

    for (char c:target) if (!isalnum(c)) {

        cout << "Invalid username\n";
        return;
    }

    string rr = upper(ask("Role O/S/G: "));
    if (rr != "O" && rr != "S" && rr != "G") {

        cout << "Invalid role\n";
        return;
    }

    if (changePassword(target, p)) {

        updateUser(target, p, rr[0], 0);
        cout << "User added\n";
        logAction(date,user,"USER-ADD",target);
    }

}

// ==================================================
// MODULE 2: TAG DECODER
// ==================================================
// M2: validate tag; return error or OK and send decoded fields via pointers.
string parseTagZ(string tag, string *mine, int *employee, char *shift, int *skill, char *check) {

    tag = upper(trim(tag));
    if (tag.size() != TAG_LENGTH || tag[3] != '-' || tag[8] != '-'
        || tag[11] != '-') return "FORMAT";
    // The star writes the decoded value into the caller's variable through a pointer.
    *mine = tag.substr(0, 3);
    for (int i = 0; i < 3; i++) {

        if (!isalpha((*mine)[i])) return "MINE";
    }

    // Read four characters starting at index 4 and convert them to an integer.
    *employee = number(tag.substr(4, 4));
    if (*employee < EMP_MIN || *employee > EMP_MAX) return "EMPLOYEE";
    *shift = tag[9];
    if (*shift < 'A' || *shift > 'C') return "SHIFT";
    // Subtract the character zero to turn a digit into a number.
    *skill = tag[10] - '0';
    if (*skill < 1 || *skill > SKILLS) return "SKILL";
    // Multiply the employee digits by 1, 2, 3 and 4.
    int sum = 0;
    for (int i = 0; i < 4; i++) sum += (i + 1)*(tag[4 + i] - '0');
    sum += 5*(*skill);
    // The remainder determines the check character; 10 is represented by X.
    int rem = sum%CHECK_MOD;
    if (rem == 10) *check = 'X';
    else *check = char('0' + rem);
    if (tag[12] != *check) return "CHECK";
    return "OK";
}

// M2: interactive tag decoder.
void decode() {

    string m;
    int e, k;
    char s, c;
    string result = parseTagZ(ask("Tag: "), &m, &e, &s, &k, &c);
    if (result == "OK") cout << "Mine " << m << ", Employee " << e << ", Shift " << s << ", "
        << SKILL[k - 1] << '\n';
    else {

        cout << result;
        if (result == "CHECK") cout << " Correct character: " << c;
        cout << '\n';
    }

}

// ==================================================
// MODULE 3: WORKER REGISTRY
// ==================================================
// M3: allocate parallel arrays and load valid records; return accepted count.
int load(string*&tags, string*&people, int*&hours, string*&medical) {

    ifstream in("workers.txt");
    int count = 0;
    if (!(in >> count) || count < 0) {

        cout << "Missing or invalid workers.txt\n";
        return -1;
    }

    // Each index represents one worker in all four arrays.
    tags = new string[count];
    people = new string[count];
    hours = new int[count];
    medical = new string[count];
    // Open the rejected-record file for writing.
    ofstream rejected("rejected.txt");
    string line;
    getline(in, line);
    int n = 0, bad = 0;
    for (int i = 0; i < count; i++) {

        getline(in, line);
        string fields[4];
        int f = 0;
        bool extra = false;
        string cleanLine = trim(line);
        for (int pos = 0; pos < (int)cleanLine.size(); pos++) {

            char c = cleanLine[pos];
            if (isspace(c)) {

                if (f < 4 && !fields[f].empty()) f++;
            }
            else if (f < 4) fields[f] += c;
            else extra = true;
        }

        string tag = upper(fields[0]), m;
        int e, k;
        char s, c;
        string err = parseTagZ(tag, &m, &e, &s, &k, &c);
        if (err == "OK") {

            for (int j = 0; j < n; j++) if (tags[j] == tag) err = "DUPLICATE";
        }

        int h = number(fields[2]);
        if (err == "OK" && (extra || fields[1].empty() || h < 0 || dayNumber(fields[3]) < 0)) err
            = "DATA";
        // Reject invalid records and continue with the next input line.
        if (err != "OK") {

            rejected << line << " > " << err << '\n';
            bad++;
            continue;
        }

        tags[n] = tag;
        // All parallel arrays use the same index for the same worker.
        people[n] = fields[1];
        hours[n] = h;
        medical[n] = fields[3];
        n++;
    }

    cout << n << " loaded, " << bad << " rejected\n";
    return n;
}

// M3: rewrite the worker file from parallel arrays.
void save(string *tags, string *people, int *hours, string *medical, int n) {

    ofstream out("workers.txt");
    if (!out) {

        cout << "Cannot save workers.txt\n";
        return;
    }

    out << n << '\n';
    for (int i = 0; i < n; i++) out << tags[i] << ' ' << names(people[i], ' ', '_') << ' '
        << hours[i] << ' ' << medical[i] << '\n';
}

// M3: print aligned table headings.
void heading() {

    cout << left << setw(16) << "Tag" << setw(24) << "Name" << setw(8) << "Shift" << setw(12)
        << "Skill" << setw(8) << "Hours" << "Medical\n";
}

// M3: print one validated worker record.
void row(string tag, string person, int hours, string medical) {

    cout << left << setw(16) << tag << setw(24) << names(person, '_', ' ') << setw(8) << tag[9]
        << setw(12) << SKILL[tag[10] - '1'] << setw(8) << hours << medical.substr(0, 2) << '/'
        << medical.substr(2) << '\n';
}

// M3: print all worker records.
void show(string *tags, string *people, int *hours, string *medical, int n) {

    heading();
    for (int i = 0; i < n; i++) row(tags[i], people[i], hours[i], medical[i]);
}

// M3: resize parallel arrays, optionally skipping a deleted index.
void resizeWorkers(string*&tags, string*&people, int*&hours, string*&medical, int n, int size,
    int skip) {

    // Allocate new arrays, copy records, then release the old arrays.
    string *t = new string[size];
    string *p = new string[size];
    string *m = new string[size];
    int *h = new int[size];
    int j = 0;
    for (int i = 0; i < n; i++) {

        // Skip the deleted worker when copying into the new arrays.
        if (i == skip) continue;
        t[j] = tags[i];
        p[j] = people[i];
        h[j] = hours[i];
        m[j] = medical[i];
        j++;
    }

    // Release dynamically allocated memory before replacing or leaving the arrays.
    delete[] tags;
    delete[] people;
    delete[] hours;
    delete[] medical;
    tags = t;
    people = p;
    hours = h;
    medical = m;
}

// M3: add, edit or delete a worker; save immediately.
void editWorkers(string*&tags, string*&people, int*&hours, string*&medical, int &n) {

    string choice = ask("1 Add  2 Change hours  3 Medical date  4 Delete: ");
    if (choice != "1" && choice != "2" && choice != "3" && choice != "4") return;
    string tag = upper(trim(ask("Tag: ")));
    int i = 0;
    while (i < n && tags[i] != tag) i++;
    if (choice == "1") {

        string m;
        int e, k;
        char s, c;
        string err = parseTagZ(tag, &m, &e, &s, &k, &c);
        if (err != "OK" || i < n) {

            if (i < n) cout << "DUPLICATE\n";
            else cout << err << '\n';
            return;
        }

        string p = trim(ask("Name: "));
        int h = number(ask("Hours: "));
        string date = ask("Medical DDMM: ");
        if (p.empty() || h < 0 || dayNumber(date) < 0) {

            cout << "Invalid data\n";
            return;
        }

        resizeWorkers(tags, people, hours, medical, n, n + 1, - 1);
        tags[n] = tag;
        people[n] = names(p, ' ', '_');
        hours[n] = h;
        medical[n] = date;
        n++;
    }
    else {

        if (i == n) {

            cout << "Worker not found\n";
            return;
        }

        if (choice == "2") {

            int h = number(ask("New hours: "));
            if (h < 0) {

                cout << "Invalid hours\n";
                return;
            }

            hours[i] = h;
        }
        else if (choice == "3") {

            string d = ask("New medical DDMM: ");
            if (dayNumber(d) < 0) {

                cout << "Invalid date\n";
                return;
            }

            medical[i] = d;
        }
        else {

            resizeWorkers(tags, people, hours, medical, n, n - 1, i);
            n--;
        }

    }

    save(tags, people, hours, medical, n);
    cout << "Change saved.\n";
}

// ==================================================
// MODULE 4: WORKER SEARCH
// ==================================================
// M4: recursively match a whole tag against wildcard pattern.
bool pattern(string tag, string searchPattern, int i, int j) {

    // Base case: the entire pattern has been checked.
    if (j == (int) searchPattern.size()) {

        return i == (int) tag.size();
    }

    // A star can match zero characters or consume one character.
    // Wildcard matching uses recursion: i tracks the tag and j tracks the pattern.
    if (searchPattern[j] == '*') {

        if (pattern(tag, searchPattern, i, j + 1)) return true;
        if (i < (int) tag.size()) return pattern(tag, searchPattern, i + 1, j);
        return false;
    }

    if (i == (int) tag.size()) return false;
    bool matches = false;
    // Wildcard matching uses recursion: i tracks the tag and j tracks the pattern.
    if (searchPattern[j] == '?') matches = true;
    // Wildcard matching uses recursion: i tracks the tag and j tracks the pattern.
    else if (searchPattern[j] == '#') matches = isdigit(tag[i]);
    else if (toupper(searchPattern[j]) == toupper(tag[i])) matches = true;
    if (matches) return pattern(tag, searchPattern, i + 1, j + 1);
    return false;
}

// M4: search arrays by name, wildcard, skill or fitness.
void searchWorkers(string *tags, string *people, int *hours, string *medical, int n, string today) {

    string c = ask("1 Name  2 Tag pattern  3 Skill  4 Fitness: ");
    string q = upper(trim(ask("Search: ")));
    int matches = 0;
    heading();
    for (int i = 0; i < n; i++) {

        bool ok = false;
        if (c == "1") ok = contains(people[i], names(q, ' ', '_'));
        else if (c == "2") ok = pattern(tags[i], q);
        else if (c == "3") ok = upper(SKILL[tags[i][10] - '1']) == q;
        else if (c == "4") ok = fitness(hours[i], elapsed(medical[i], today)) == q;
        if (ok) {

            row(tags[i], people[i], hours[i], medical[i]);
            matches++;
        }

    }

    if (!matches) cout << "No matches\n";
    cout << matches << " matches\n";
}

// That's all that was my work Syed Hussain Ali Hashmi

// _____________________________________________________________________
// I am Muhammad Huzaifa and I am contineuing from Module 5 to Module 8.
// _____________________________________________________________________
// ==================================================
// MODULE 5: GAS MONITOR
// ==================================================
// M5: read the gas matrix; return false on missing or invalid data.
bool loadGas(double gas[][SLOTS]) {

    ifstream in("gas_log.txt");
    for (int i = 0; i < SECTIONS; i++) for (int j = 0; j < SLOTS; j++) if (!(in >> gas[i][j])) {

        cout << "Missing or invalid gas_log.txt\n";
        return false;
    }

    return true;
}

// M5: repair failed readings and return the number of failures.
int repair(double *readings, bool *failed) {

    int count = 0;
    int first = 0;
    for (int j = 0; j < SLOTS; j++) {

        // Remember which original sensor readings were invalid before repairing them.
        failed[j] = (readings[j] == - 1 || readings[j] == 0);
        if (failed[j]) count++;
    }

    while (first < SLOTS && failed[first]) first++;
    for (int j = 0; j < SLOTS; j++) {

        if (failed[j]) {

            if (j > 0) readings[j] = readings[j - 1];
            else if (first < SLOTS) readings[j] = readings[first];
            else readings[j] = 0;
            // No real reading exists.
        }

    }

    return count;
}

// M5: return section status from repaired readings and failure count.
string gasStatus(double *readings, int failures) {

    if (failures >= FAIL_LIMIT) return "SENSOR-FAIL";
    int consecutive = 0;
    bool restricted = false;
    for (int j = 0; j < SLOTS; j++) {

        if (readings[j] > CLOSE_LIMIT) return "CLOSED";
        if (readings[j] > HIGH_LIMIT) consecutive++;
        else consecutive = 0;
        if (consecutive >= CONSEC_LIMIT) return "CLOSED";
        if (readings[j] >= RESTRICT_LIMIT) restricted = true;
    }

    if (restricted) return "RESTRICTED";
    return "OPEN";
}

// M5: return status for a 1-based section without changing original readings.
string sectionStatus(double gas[][SLOTS], int section) {

    if (section < 1 || section > SECTIONS) return "INVALID";
    double r[SLOTS];
    bool failed[SLOTS];
    for (int j = 0; j < SLOTS; j++) r[j] = gas[section - 1][j];
    int n = repair(r, failed);
    return gasStatus(r, n);
}

// M5: display repaired statistics, pictures and the highest reading.
void gasMonitor() {

    double gas[SECTIONS][SLOTS];
    if (!loadGas(gas)) return;
    double highest = - 1;
    int bestSection = 0, bestSlot = 0;
    cout << left << setw(18) << "Section" << setw(8) << "Min" << setw(8) << "Max" << setw(8)
        << "Avg" << setw(8) << "Fails" << setw(15) << "Status" << "Picture\n";
    for (int i = 0; i < SECTIONS; i++) {

        string status = sectionStatus(gas, i + 1);
        bool failed[SLOTS];
        int n = repair(gas[i], failed);
        double low = gas[i][0], high = low, sum = 0;
        string picture;
        for (int j = 0; j < SLOTS; j++) {

            double x = gas[i][j];
            if (x < low) low = x;
            if (x > high) high = x;
            sum += x;
            if (n < SLOTS && (x > highest || (x == highest && j < bestSlot))) {

                highest = x;
                bestSection = i;
                bestSlot = j;
            }

            if (failed[j]) picture += 'f';
            else if (x < RESTRICT_LIMIT) picture += '.';
            else if (x <= HIGH_LIMIT) picture += 'o';
            else if (x <= CLOSE_LIMIT) picture += 'X';
            else picture += '#';
        }

        cout << fixed << setprecision(2) << left << setw(18) << SECTION[i] << setw(8) << low
            << setw(8) << high << setw(8) << sum/SLOTS << setw(8) << n << setw(15) << status
            << picture << '\n';
    }

    if (highest >= 0) cout << "Most dangerous: " << right << setfill('0') << setw(2)
        << bestSlot*SLOT_HOURS << setfill(' ') << ":00 " << SECTION[bestSection] << ' ' << highest
        << "%\n";
    else cout << "No real readings\n";
}

// ==================================================
// MODULE 6: FITNESS CHECK
// ==================================================
// M6: return elapsed days, wrapping to previous year if needed.
int elapsed(string medical, string today) {

    // Subtract calendar day numbers to calculate elapsed days.
    int d = dayNumber(today) - dayNumber(medical);
    if (d < 0) d += YEAR_DAYS;
    return d;
}

// M6: return fitness status in required priority order.
string fitness(int hours, int days) {

    // Check medical expiry first because it takes priority over rest status.
    if (days > MED_DUE) return "MEDICAL-DUE";
    if (hours >= REST_HOURS) return "REST";
    if (days >= MED_SOON) return "MEDICAL-SOON";
    return "FIT";
}

// M6: return whether fitness status permits work.
bool eligible(string status) {

    return status == "FIT" || status == "MEDICAL-SOON";
}

// M6: show fitness and current-shift counts by skill.
void fitnessReport(string *tags, string *people, int *hours, string *medical, int n, string today,
    char shift) {

    int yes[SKILLS] = {0};
    int no[SKILLS] = {0};
    cout << left << setw(24) << "Name" << setw(8) << "Days" << setw(8) << "Hours" << setw(16)
        << "Status" << "Eligibility\n";
    for (int i = 0; i < n; i++) {

        int d = elapsed(medical[i], today);
        string s = fitness(hours[i], d);
        bool ok = eligible(s);
        cout << left << setw(24) << names(people[i], '_', ' ') << setw(8) << d << setw(8)
            << hours[i] << setw(16) << s;
        if (ok) cout << "ELIGIBLE\n";
        else cout << "BLOCKED\n";
        if (tags[i][9] == shift) {

            int k = tags[i][10] - '1';
            if (ok) yes[k]++;
            else no[k]++;
        }

    }

    cout << "Shift " << shift << " summary\n";
    for (int k = 0; k < SKILLS; k++) cout << SKILL[k] << ": " << yes[k] << " eligible, " << no[k]
        << " blocked\n";
}

// MODULE 7: Read sections and requests, then sort section indexes.
// Planning constants: junction count, crew cap, walking speed and escape limit.
// Cylinder capacities in large, medium, small order.
bool sectionData(string *name,int *depth,int *score,int demand[][SKILLS],int *order) {

    ifstream a("sections.txt"), b("crew_requests.txt");
    if(!a || !b) {
        cout<<"Missing section data\n";
        return false;
    }

    int id, d, t, k, q;
    for(int i=0;i<SECTIONS;i++) {

        if(!(a>>id) || id<1 || id>SECTIONS) return false;
        if(!(a>>name[id-1]>>d>>t)) return false;
        // File IDs start at 1, but array indexes start at 0.
        depth[id-1]=d;
        // Calculate priority using integer division as required by the project.
        score[id-1]=d/DEPTH_UNIT*DEPTH_WEIGHT+t/TON_UNIT;
        order[i]=i;
    }

    while(b>>id>>k>>q) {

        if(id<1 || id>SECTIONS || k<1 || k>SKILLS || q<0) return false;
        // Rows represent sections; columns represent skill levels.
        demand[id-1][k-1]+=q;
    }

    for(int i=0;i<SECTIONS;i++) for(int j=i+1;j<SECTIONS;j++) {

        // Compare section indexes rather than moving the original section records.
        int x=order[i], y=order[j];
        if(score[y]>score[x] || (score[y]==score[x] && depth[y]>depth[x])) {

            order[i]=y;
            order[j]=x;
        }

    }

    return true;
}

void demandReport(string *name,int *score,int demand[][SKILLS],int *order) {

    int totals[SKILLS]={0};
    for(int i=0;i<SECTIONS;i++) cout<<name[order[i]]<<" priority "<<score[order[i]]<<'\n';
    cout<<"Section ";
    for(int k=0;k<SKILLS;k++) cout<<SKILL[k]<<' ';
    cout<<"Total\n";
    for(int i=0;i<SECTIONS;i++) {

        int sum=0;
        cout<<name[i]<<' ';
        for(int k=0;k<SKILLS;k++) {
            cout<<demand[i][k]<<' ';
            sum+=demand[i][k];
            totals[k]+=demand[i][k];
        }

        cout<<sum<<'\n';
    }

    cout<<"Totals ";
    for(int k=0;k<SKILLS;k++) cout<<totals[k]<<' ';
    cout<<'\n';
}

// MODULE 10: recursively explore every safe path.
void escapeSearch(int at,int map[][JUNCTIONS],bool *blocked,bool *visited,string *name,string path,
    int metres,int hops,int &count,double &best,int &bestDistance,string &bestPath) {

    // Recursive base case: junction zero is the exit.
    if(at==0) {

        count++;
        // Convert distance to decimal minutes and add intermediate-junction delays.
        double time=double(metres)/WALK_MPM_K+JUNCTION_DELAY*(hops-1);
        if(best<0 || time<best || (time==best && metres<bestDistance)) {

            best=time;
            bestDistance=metres;
            bestPath=path;
        }

        return;
    }

    // Mark the current junction to prevent cycles in this path.
    visited[at]=true;
    for(int j=0;j<JUNCTIONS;j++) {

        if(map[at][j]>0 && !blocked[j] && !visited[j]) {

            string next="EXIT";
            if(j>0) next=name[j-1];
            // Explore the next junction recursively with updated distance and path.
            escapeSearch(j,map,blocked,visited,name,path+" -> "+next,metres+map[at][j],hops+1,count,
                best,bestDistance,bestPath);
        }

    }

    // Backtrack so other possible paths may use this junction.
    visited[at]=false;
}

bool routes(string *name,string *gas,double *minutes,string *description) {

    int map[JUNCTIONS][JUNCTIONS];
    bool blocked[JUNCTIONS]={false};
    ifstream in("tunnels.txt");
    if(!in) return false;
    for(int i=0;i<JUNCTIONS;i++) for(int j=0;j<JUNCTIONS;j++) if(!(in>>map[i][j])) return false;
    for(int i=0;i<SECTIONS;i++) blocked[i+1]=(gas[i]=="CLOSED" || gas[i]=="SENSOR-FAIL");
    for(int i=0;i<SECTIONS;i++) {

        minutes[i]=-1;
        int count=0, distance=0;
        string path;
        bool visited[JUNCTIONS]={false};
        if(!blocked[i+1]) escapeSearch(i+1,map,blocked,visited,name,name[i],0,0,count,minutes[i],
            distance,path);
        description[i]=(path.empty()?name[i]:path)+" metres="+to_string(distance)+" paths="
            +to_string(count);
        if(minutes[i]<0) description[i]+=" NO-ESCAPE";
        else if(minutes[i]>ESCAPE_LIMIT) description[i]+=" LONG-ESCAPE";
    }

    return true;
}

// MODULE 9: try all combinations with the minimum possible cylinder count.
void oxyPackR(int size,int left,int total,int need,int *current,int *best,int &minCylinders,
    int &extra) {

    // Base case: assign all remaining cylinders to the last size.
    if(size==2) {

        current[size]=left;
        total+=left*CYL[size];
        // Accept only sufficient oxygen and prefer less unused oxygen.
        if(total>=need && total-need<extra) {

            extra=total-need;
            minCylinders=current[0]+current[1]+current[2];
            for(int i=0;i<3;i++) best[i]=current[i];
        }

        return;
    }

    for(int i=0;i<=left;i++) {
        current[size]=i;
        oxyPackR(size+1,left-i,total+i*CYL[size],need,current,best,minCylinders,extra);
    }

}

void oxygen(int need,int *best,int &extra) {

    int current[3]={0};
    // Round up using the largest cylinder to find the minimum possible count.
    int minCylinders=(need+CYL[0]-1)/CYL[0];
    extra=CYL[0];
    // Start recursion at the large-cylinder category.
    oxyPackR(0,minCylinders,0,need,current,best,minCylinders,extra);
}

// MODULE 11: append an action with the next daily serial.
void logAction(string date,string user,string action,string detail) {

    ifstream in("mine_log.txt");
    string line,last;
    while(getline(in,line)) if(!line.empty()) last=line;
    // Start a new daily log at serial 1 unless the previous entry has the same date.
    int serial=1;
    if(last.substr(0,4)==date && last.size()>=9) serial=number(last.substr(5,4))+1;
    // Append mode preserves previous log entries.
    ofstream out("mine_log.txt",ios::app);
    out<<date<<'-'<<setfill('0')<<setw(4)<<right<<serial<<" > "<<user<<" > "<<action<<" > "<<detail
        <<'\n';
}

void viewLog() {

    ifstream in("mine_log.txt");
    string lines[LOG_VIEW_LIMIT],line;
    int n=0;
    while(getline(in,line)) {
        lines[n%LOG_VIEW_LIMIT]=line;
        n++;
    }

    for(int i=n-1;i>=0 && i>=n-LOG_VIEW_LIMIT;i--) cout<<lines[i%LOG_VIEW_LIMIT]<<'\n';
}

// MODULE 8: choose the best available worker of a skill.
int chooseWorker(string *tags,int *hours,int *state,int n,int skill,bool standby) {

    // Minus one means no suitable worker has been found yet.
    int best=-1;
    for(int i=0;i<n;i++) if(state[i]==0 && tags[i][10]-'0'==skill) {

        if(best<0) best=i;
        else if(standby && (hours[i]>hours[best] || (hours[i]==hours[best] && tags[i].substr(4,
            4)>tags[best].substr(4,4)))) best=i;
        else if(!standby && (hours[i]<hours[best] || (hours[i]==hours[best] && tags[i].substr(4,
            4)<tags[best].substr(4,4)))) best=i;
    }

    return best;
}

void assignCrew(string *tags,int *hours,string *medical,int n,string date,char shift,int *state,
    int demand[][SKILLS],int *order,string *gas,double *minutes,string *status,
    int given[][SKILLS]) {

    for(int i=0;i<n;i++) {

        // Worker state codes: -3 other shift, -2 blocked, -1 standby, 0 available, positive section
        // ID.
        state[i]=-3;
        if(tags[i][9]==shift) {

            state[i]=-2;
            if(eligible(fitness(hours[i],elapsed(medical[i],date))) && tags[i].substr(6,
                2)!="13") state[i]=0;
        }

    }

    for(int k=1;k<=SKILLS;k++) {
        int i=chooseWorker(tags,hours,state,n,k,true);
        // Reserve this worker for rescue standby before assigning crews.
        if(i>=0) state[i]=-1;
    }

    for(int p=0;p<SECTIONS;p++) {

        // Process sections in priority order.
        int s=order[p], total=0;
        status[s]="STAFFED";
        if(gas[s]=="CLOSED" || gas[s]=="SENSOR-FAIL") status[s]=gas[s];
        else if(minutes[s]<0) status[s]="NO-ESCAPE";
        else if(minutes[s]>ESCAPE_LIMIT) status[s]="LONG-ESCAPE";
        else if(demand[s][4]==0) status[s]="NO-FOREMAN";
        if(status[s]!="STAFFED") continue;
        // Assign higher skills first, starting with foremen (index 4).
        for(int k=4;k>=0;k--) {

            for(int q=0;q<demand[s][k];q++) {

                if(gas[s]=="RESTRICTED" && total>=CAP) break;
                int i=chooseWorker(tags,hours,state,n,k+1,false);
                if(i<0) break;
                // Mark the worker assigned so they cannot be selected again.
                state[i]=s+1;
                given[s][k]++;
                total++;
            }

            // Cancel staffing if the required foremen cannot be supplied.
            if(k==4 && given[s][k]!=demand[s][k]) {

                for(int i=0;i<n;i++) if(state[i]==s+1) state[i]=0;
                given[s][k]=0;
                status[s]="CANCELLED";
                break;
            }

        }

    }

}

void crewOutput(ostream &out,string *name,string *people,string *tags,int *state,int n,
    string *status,string *gas,int demand[][SKILLS],int given[][SKILLS]) {

    out<<"Rescue standby:\n";
    for(int i=0;i<n;i++) if(state[i]==-1) out<<people[i]<<'\n';
    for(int s=0;s<SECTIONS;s++) {

        out<<name[s]<<" "<<status[s]<<'\n';
        int total=0;
        for(int k=0;k<SKILLS;k++) total+=given[s][k];
        for(int k=0;k<SKILLS;k++) if(demand[s][k]>0) {

            string result="SHORT";
            if(given[s][k]==demand[s][k]) result="FULL";
            else if(gas[s]=="RESTRICTED" && total>=CAP && status[s]=="STAFFED") result="CAPPED";
            else if(given[s][k]==0) result="NONE";
            out<<SKILL[k]<<" asked "<<demand[s][k]<<" given "<<given[s][k]<<' '<<result<<' ';
            for(int i=0;i<n;i++) if(state[i]==s+1 && tags[i][10]-'1'==k) out<<people[i]<<' ';
            out<<'\n';
        }

    }

}

// MODULE 12: report using indexes, without rearranging workers.
void report(ostream &out,string *name,int *depth,string *gas,double *minutes,string *status,
    int demand[][SKILLS],int given[][SKILLS],string *tags,string *people,int *hours,int *state,
    int n) {

    int totals[3]={0}, order[SECTIONS];
    double rate[SECTIONS];
    for(int k=0;k<SKILLS;k++) {

        int counts[4]={0};
        for(int i=0;i<n;i++) if(tags[i][10]-'1'==k && state[i]>=-2) {
            int c=0;
            if(state[i]==-1)c=1;
            else if(state[i]==0)c=2;
            else if(state[i]==-2)c=3;
            counts[c]++;
        }

        out<<SKILL[k]<<" assigned/standby/unused/blocked: ";
        for(int c=0;c<4;c++) out<<counts[c]<<' ';
        out<<'\n';
    }

    for(int s=0;s<SECTIONS;s++) {

        int a=0,g=0;
        for(int k=0;k<SKILLS;k++) {
            a+=demand[s][k];
            g+=given[s][k];
        }

        rate[s]=-1;
        if(a>0) rate[s]=100.0*g/a;
        order[s]=s;
        out<<name[s]<<' '<<gas[s]<<' '<<status[s]<<" escape "<<fixed<<setprecision(2)<<minutes[s]
            <<'\n';
        int best[3]={0},extra;
        oxygen(g*(OXY_BASE+depth[s]/OXY_DEPTH),best,extra);
        for(int k=0;k<3;k++) totals[k]+=best[k];
    }

    for(int i=0;i<SECTIONS;i++) for(int j=i+1;j<SECTIONS;j++) {
        int a=order[i],b=order[j];
        if(rate[b]>rate[a] || (rate[b]==rate[a] && depth[b]>depth[a])) {
            order[i]=b;
            order[j]=a;
        }
    }

    out<<"Fill rankings\n";
    for(int i=0;i<SECTIONS;i++) if(rate[order[i]]>=0) out<<name[order[i]]<<' '<<rate[order[i]]
        <<"%\n";
    out<<"Cylinder totals L/M/S: "<<totals[0]<<' '<<totals[1]<<' '<<totals[2]<<'\n';
    // Store worker indexes for ranking without changing the original worker arrays.
    int *rank=new int[n];
    int count=0;
    for(int i=0;i<n;i++) if(state[i]!=-3) rank[count++]=i;
    for(int i=0;i<count;i++) for(int j=i+1;j<count;j++) {
        int a=rank[i],b=rank[j];
        if(hours[b]>hours[a] || (hours[b]==hours[a] && tags[b].substr(4,4)<tags[a].substr(4,4))) {
            rank[i]=b;
            rank[j]=a;
        }
    }

    out<<"Worker rankings\n";
    for(int i=0;i<count;i++) out<<people[rank[i]]<<' '<<hours[rank[i]]<<'\n';
    // Free the temporary ranking array.
    delete[] rank;
    out<<"Shift sealed: MG-9\n";
}

// Shared menu for planning modules.
void planning(string choice,string user,string date,char shift,string *tags,string *people,
    int *hours,string *medical,int n) {

    string name[SECTIONS],gas[SECTIONS],desc[SECTIONS],status[SECTIONS];
    int depth[SECTIONS],score[SECTIONS],order[SECTIONS],demand[SECTIONS][SKILLS]={0},
        given[SECTIONS][SKILLS]={0};
    double readings[SECTIONS][SLOTS],minutes[SECTIONS];
    if(choice=="9") {
        int need=number(ask("Minutes (0 for section plan): "));
        if(need<0 || need>100000) return;
        if(need>0) {
            int best[3],extra;
            oxygen(need,best,extra);
            cout<<"Large/Medium/Small: "<<best[0]<<' '<<best[1]<<' '<<best[2]<<" Extra: "<<extra
                <<'\n';
            return;
        }
    }

    // Load section data before running the dependent planning modules.
    if(!sectionData(name,depth,score,demand,order)) return;
    if(choice=="7") {
        demandReport(name,score,demand,order);
        return;
    }

    if(!loadGas(readings)) return;
    for(int i=0;i<SECTIONS;i++) gas[i]=sectionStatus(readings,i+1);
    // Check escape routes before deciding whether a section can be staffed.
    if(!routes(name,gas,minutes,desc)) {
        cout<<"Missing or invalid tunnels.txt\n";
        return;
    }

    if(choice=="10") {
        ofstream out("escape_"+date+".txt");
        for(int i=0;i<SECTIONS;i++) {
            cout<<desc[i]<<" minutes="<<fixed<<setprecision(2)<<minutes[i]<<'\n';
            out<<desc[i]<<" minutes="<<fixed<<setprecision(2)<<minutes[i]<<'\n';
        }
        return;
    }

    string file="crew_"+date+"_"+shift+".txt";
    ifstream old(file);
    // Prevent assigning the same shift twice when a saved crew file exists.
    if(choice=="8" && old) {
        cout<<"Already assigned\n";
        string line;
        while(getline(old,line))cout<<line<<'\n';
        return;
    }

    int *state=new int[n];
    assignCrew(tags,hours,medical,n,date,shift,state,demand,order,gas,minutes,status,given);
    if(choice=="8") {
        ofstream out(file);
        crewOutput(out,name,people,tags,state,n,status,gas,demand,given);
        crewOutput(cout,name,people,tags,state,n,status,gas,demand,given);
        // Save a machine-readable section so later modules can reload assignments.
        out<<"DATA\n";
        for(int s=0;s<SECTIONS;s++){
            out<<status[s];
            for(int k=0;k<SKILLS;k++)out<<' '<<given[s][k];
            out<<'\n';
        }

        for(int i=0;i<n;i++)out<<tags[i]<<' '<<state[i]<<'\n';
        logAction(date,user,"ASSIGN",file);
    }

    else if(!old) cout<<"Run crew assignment first.\n";
    else {

        string line;
        while(getline(old,line) && line!="DATA") {
        }

        if(!old) {
            cout<<"Invalid saved crew file\n";
            delete[] state;
            return;
        }

        for(int s=0;s<SECTIONS;s++){
            old>>status[s];
            for(int k=0;k<SKILLS;k++)old>>given[s][k];
        }

        for(int i=0;i<n;i++) if(state[i]>=-1) state[i]=0;
        string tag;
        int value;
        while(old>>tag>>value) for(int i=0;i<n;i++)if(tags[i]==tag)state[i]=value;
        if(choice=="9") {
            for(int s=0;s<SECTIONS;s++){
                int g=0;
                for(int k=0;k<SKILLS;k++)g+=given[s][k];
                if(g>0){
                    int need=g*(OXY_BASE+depth[s]/OXY_DEPTH),best[3],extra;
                    oxygen(need,best,extra);
                    cout<<name[s]<<" need "<<need<<" L/M/S "<<best[0]<<' '<<best[1]<<' '<<best[2]
                        <<" extra "<<extra<<'\n';
                }
            }
        }

        else if(choice=="12") {
            string f="shift_report_"+date+"_"+shift+".txt";
            ofstream out(f);
            report(out,name,depth,gas,minutes,status,demand,given,tags,people,hours,state,n);
            report(cout,name,depth,gas,minutes,status,demand,given,tags,people,hours,state,n);
            logAction(date,user,"REPORT",f);
        }

    }

    delete[] state;
}

// Integration: share arrays between modules and enforce role permissions.
string workerText(string *tags,string *people,int *hours,string *medical,int n) {

    string result=to_string(n)+"\n";
    for(int i=0;i<n;i++) result+=tags[i]+" "+people[i]+" "+to_string(hours[i])+" "+medical[i]+"\n";
    return result;
}

// Store the last three snapshots across login sessions, with their owners.
void rememberChange(string *history, string *owners, int &count, string before, string user) {
    if (count == UNDO_LIMIT) {
        for (int i = 1; i < count; i++) {
            history[i-1] = history[i];
            owners[i-1] = owners[i];
        }
        count--;
    }
    history[count] = before;
    owners[count] = user;
    count++;
}

// Only the owner of the newest change can restore its previous worker file.
bool undoChange(string *history, string *owners, int &count, string user, string date) {
    if (count == 0) { cout << "No change to undo\n"; return false; }
    if (owners[count-1] != user) {
        cout << "Undo refused: newest change belongs to " << owners[count-1] << '\n';
        return false;
    }
    ofstream out("workers.txt");
    if (!out) { cout << "Cannot save workers.txt\n"; return false; }
    out << history[count-1];
    out.close();
    if (!out) return false;
    count--;
    logAction(date,user,"UNDO","Worker change reversed");
    cout << "Undo complete\n";
    return true;
}

// Display only the choices permitted for the authenticated role.
void showMenu(string user, char role, string date, char shift) {
    cout << "\n========================================\n"
         << "             MINE GUARD 4.1\n"
         << "========================================\n"
         << "User: " << user << " | Date: " << date << " | Shift: " << shift << '\n';
    if (role == 'O') cout << "1 User management\n";
    if (role != 'G') cout << "2 Decode tag\n3 Worker registry\n";
    cout << "4 Search workers\n";
    if (role != 'G') cout << "5 Gas monitor\n6 Fitness report\n7 Section demand\n"
        "8 Crew assignment\n9 Oxygen planner\n10 Escape routes\n11 Undo / log\n";
    cout << "12 Shift report\n0 Logout\n========================================\n";
}

// Load workers and dispatch menu choices; history belongs to the whole run.
void menu(string user, char role, string today, char shift, string *history, string *owners,
    int &historyCount) {
    string *tags = nullptr, *people = nullptr, *medical = nullptr;
    int *hours = nullptr;
    int workerCount = load(tags, people, hours, medical);
    while (cin) {
        showMenu(user,role,today,shift);
        string choice = ask("Choice: ");
        if (choice == "0" || !cin) break;
        if (choice == "1" && role == 'O') userMenu(user,today);
        else if (choice == "2" && role != 'G') decode();
        else if (choice == "3" && role != 'G' && workerCount >= 0) {
            show(tags,people,hours,medical,workerCount);
            if (ask("Edit workers? y/n: ") == "y") {
                string before = workerText(tags,people,hours,medical,workerCount);
                int oldCount = workerCount;
                editWorkers(tags,people,hours,medical,workerCount);
                if (before != workerText(tags,people,hours,medical,workerCount)) {
                    rememberChange(history,owners,historyCount,before,user);
                    string action = "EDIT";
                    if (workerCount > oldCount) action = "ADD";
                    if (workerCount < oldCount) action = "DELETE";
                    logAction(today,user,action,"Worker registry changed");
                }
            }
        }
        else if (choice == "4" && workerCount >= 0) searchWorkers(tags,people,hours,medical,
            workerCount,today);
        else if (choice == "5" && role != 'G') gasMonitor();
        else if (choice == "6" && role != 'G' && workerCount >= 0) fitnessReport(tags,people,hours,
            medical,workerCount,today,shift);
        else if ((choice=="7" || choice=="8" || choice=="9" || choice=="10") && role!='G'
            && workerCount>=0) planning(choice,user,today,shift,tags,people,hours,medical,
            workerCount);
        else if (choice=="12" && workerCount>=0) planning(choice,user,today,shift,tags,people,hours,
            medical,workerCount);
        else if (choice=="11" && role!='G') {
            string option = "1";
            if (role=='O') option=ask("1 Undo  2 View log: ");
            if (option=="2" && role=='O') viewLog();
            else if (option=="1" && undoChange(history,owners,historyCount,user,today)) {
                delete[] tags; delete[] people; delete[] hours; delete[] medical;
                workerCount=load(tags,people,hours,medical);
            }
        }
        else cout << "Unavailable option or data\n";
    }
    delete[] tags; delete[] people; delete[] hours; delete[] medical;
}

// Integration: login, validate date and shift, then start menu.
void run() {
    string user, date, shift;
    char role;
    int failedTries = 0, historyCount = 0;
    string history[UNDO_LIMIT], owners[UNDO_LIMIT];
    while (cin) {
        do {
            date = ask("Today DDMM (blank to exit): ");
            if (!cin || date.empty()) return;
            if (dayNumber(date)<0) cout << "Invalid date\n";
        } while (dayNumber(date)<0);
        if (!login(user,role,date,failedTries)) return;
        do {
            shift = upper(ask("Shift A/B/C: "));
            if (!cin) return;
        } while (shift!="A" && shift!="B" && shift!="C");
        logAction(date,user,"LOGIN","Shift "+shift);
        menu(user,role,date,shift[0],history,owners,historyCount);
    }
}

// Start the application.
int main() {

    run();
    return 0;
}

// We Muhammad Huzaifa and Muhammad Burhan Moeed mixed our Modules for the sake---
// of the perfection of this code. Without this mixup, this code might not work properly.
// ============================
// Workdone from Module 5 to 12
// ============================

// __________________________________________
// Muhammad Huzaifa and Muhammad Burhan Moeed
// __________________________________________
