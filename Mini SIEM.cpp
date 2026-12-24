#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int MAX = 100;
const string FILE_NAME = "events.txt";
struct Event {
int id;
string time, type, severity, desc;};
int nextId(Event e[], int n) {
return (n == 0) ? 101 : e[n - 1].id + 1;}
void save(Event e[], int n) {
ofstream out(FILE_NAME);
for (int i = 0; i < n; i++)
out << e[i].id << "|" << e[i].time << "|" << e[i].type << "|" << e[i].severity << "|" << e[i].desc << endl;
cout << "Saved " << n << " event(s)" << endl;
}

int load(Event e[]) {
ifstream in(FILE_NAME);
int n = 0;
if (!in) {
e[0] = {101, "2026-12-12 09:00", "LOGIN", "NORMAL", "Admin logged in"};
e[1] = {102, "2026-12-12 09:15", "FILE_ACCESS", "MEDIUM", "Opened report.pdf"};
e[2] = {103, "2026-12-12 09:30", "ALERT", "HIGH", "Failed SSH logins"};
save(e, 3);
return 3;}
string line;
while (getline(in, line) && n < MAX) {
if (line.empty()) continue;
size_t p1 = line.find('|');
size_t p2 = line.find('|', p1 + 1);
size_t p3 = line.find('|', p2 + 1);
size_t p4 = line.find('|', p3 + 1);
e[n++] = {
stoi(line.substr(0, p1)),
line.substr(p1 + 1, p2 - p1 - 1),
line.substr(p2 + 1, p3 - p2 - 1),
line.substr(p3 + 1, p4 - p3 - 1),
line.substr(p4 + 1)};}
cout << "Loaded " << n << " event(s).\n";
return n;}
void show(Event e[], int n) {
if (n == 0) { cout << "No events.\n"; return; }
for (int i = 0; i < n; i++)
cout << "ID: " << e[i].id << " | " << e[i].time << " | " << e[i].type << " | " << e[i].severity << endl << e[i].desc << "\n------------------------" << endl;}
void simLogin(Event e[], int& n, int& failed) {
if (n >= MAX) { cout << "Log is full!\n"; return; }
string time, user, pass;
cout << "Timestamp "; getline(cin, time);
cout << "Username "; getline(cin, user);
cout << "Password "; getline(cin, pass);

if (user == "admin" && pass == "pass123") {
failed = 0;
e[n] = {nextId(e, n), time, "LOGIN", "NORMAL", "User logged in"};
cout << "[SUCCESS] Recorded as NORMAL (ID " << e[n].id << ")" << endl;} 
else {
failed++;
if (failed >= 3) {
e[n] = {nextId(e, n), time, "ALERT", "CRITICAL", "Brute-force: " + to_string(failed) + " failed attempts"};
cout << "[CRITICAL ALERT] Brute-force detected! (ID " << e[n].id << ")" << endl;} 
else {
e[n] = {nextId(e, n), time, "LOGIN_FAILED", "MEDIUM", "Failed login for " + user};
cout << "[WARNING] Invalid login! (ID " << e[n].id << endl;}
}
n++;}

void addEvent(Event e[], int& n) {
if (n >= MAX) { cout << "Log is full!\n"; return; }
Event x;
x.id = nextId(e, n);
cout << "Timestamp: "; getline(cin, x.time);
cout << "Type (LOGIN/FILE_ACCESS/ALERT): "; getline(cin, x.type);
while (true) {
cout << "Severity (NORMAL/LOW/MEDIUM/HIGH/CRITICAL): ";
getline(cin, x.severity);
if (x.severity == "NORMAL" || x.severity == "LOW" || x.severity == "MEDIUM" ||
x.severity == "HIGH" || x.severity == "CRITICAL") break;
cout << "Invalid! Dubara likhein" << endl;}
cout << "Description: "; getline(cin, x.desc);
if (x.time.empty() || x.type.empty() || x.desc.empty()) {
cout << "Empty fields are not Allowed" << endl;
return;}
e[n++] = x;
cout << "Event added! (ID " << x.id << ")" << endl;}

void search(Event e[], int n) {
int ch; string q;
cout << "1. By Severity  2. By Keyword: ";
if (!(cin >> ch)) { cin.clear(); cin.ignore(1000, '\n'); return; }
cin.ignore(1000, '\n');
cout << "Search term: "; getline(cin, q);

bool found = false;
for (int i = 0; i < n; i++) {
if ((ch == 1 && e[i].severity == q) || (ch == 2 && e[i].desc.find(q) != string::npos)) {
cout << "ID " << e[i].id << " | " << e[i].time << " | " << e[i].type << " | " << e[i].severity << "\n" << e[i].desc << endl;
found = true;}
}
if (!found) cout << "Koi event nahi mila.\n";
}

void summary(Event e[], int n) {
int norm = 0, low = 0, med = 0, high = 0, crit = 0;
for (int i = 0; i < n; i++) {
if (e[i].severity == "NORMAL") norm++;
else if (e[i].severity == "LOW") low++;
else if (e[i].severity == "MEDIUM") med++;
else if (e[i].severity == "HIGH") high++;
else if (e[i].severity == "CRITICAL") crit++;}
cout << "Total: " << n << " | NORMAL: " << norm << " | LOW: " << low << " | MEDIUM: " << med << " | HIGH: " << high << " | CRITICAL: " << crit << endl;}

int main() {
Event events[MAX];
int n = load(events), failed = 0, ch = 0;
while (ch != 7) {
cout << "\n1.Display  2.Login  3.Add  4.Search  5.Summary  6.Save  7.Save & Exit\nChoice: ";
if (!(cin >> ch)) { cin.clear(); cin.ignore(1000, '\n'); continue; }
cin.ignore(1000, '\n');

if (ch == 1) show(events, n);
else if (ch == 2) simLogin(events, n, failed);
else if (ch == 3) addEvent(events, n);
else if (ch == 4) search(events, n);
else if (ch == 5) summary(events, n);
else if (ch == 6 || ch == 7) save(events, n);
else cout << "Invalid choice" << endl;}
cout << "Goodbye" << endl;
return 0;
}