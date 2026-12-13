#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <queue>
#include <stack>
#include <algorithm>
#include <stdexcept>
#include <cstring>
#include <cmath>
#include <cstdlib>
using namespace std;
const double MAX_AREA = 1000.0;
const double MAX_QTY = 100000.0;
const double MAX_MONEY = 10000000.0;
const double EPS = 0.0001;
const string SEASONS[3] = {"Kharif", "Rabi", "Summer"};
const string RES_TYPES[5] = {"Seed", "Fertilizer", "Pesticide", "Water", "Labour"};
const string RATE_TEXT[4] = {"Seed rate (kg per acre)", "Fertilizer (kg per acre)",
                             "Pesticide (litre per acre)", "Water need (units per acre)"};
const string ACT_TYPES[4] = {"Sowing", "Irrigation", "Fertilizing", "Harvesting"};
const string ACT_STATUS[3] = {"Pending", "Done", "Cancelled"};
const string STATUSES[5] = {"Planned", "Sown", "Growing", "Harvested", "Cancelled"};
const bool MOVES[5][5] = {{0, 1, 0, 0, 1},
                          {0, 0, 1, 0, 0},
                          {0, 0, 0, 1, 0},
                          {0, 0, 0, 0, 0},
                          {0, 0, 0, 0, 0}};
class Resource;
Resource* findByType(const string& type);
void saveAll();
stack<string> recent;
list<string> errors;
inline bool isBlank(const string& s) { return s.find_first_not_of(" \t") == string::npos; }
string num(double x) {
    stringstream ss;
    ss << fixed << setprecision(2) << x;
    return ss.str();
}
string tidy(string s) {
    for(size_t i = 0; i < s.size(); i++)
        s[i] = (i == 0) ? toupper(s[i]) : tolower(s[i]);
    return s;
}
vector<string> split(const string& line) {
    vector<string> parts;
    string item;
    stringstream ss(line);
    while(getline(ss, item, '|')) parts.push_back(item);
    return parts;
}
string readText(const string& prompt) {
    string s;
    cout << prompt;
    if(!getline(cin, s)) {
        cout << "\nInput closed. Saving and exiting.\n";
        saveAll();
        exit(0);
    }
    if(isBlank(s)) throw invalid_argument("This field cannot be blank");
    s.erase(0, s.find_first_not_of(" \t"));
    s.erase(s.find_last_not_of(" \t") + 1);
    if(s.find('|') != string::npos) throw invalid_argument("The character | is not allowed");
    return s;
}
int readValue(const string& prompt, int lo, int hi) {
    string s = readText(prompt);
    size_t used = 0;
    int v = 0;
    try { v = stoi(s, &used); } catch(exception&) { used = 0; }
    if(used != s.size()) throw invalid_argument("Please enter a whole number");
    if(v < lo || v > hi)
        throw out_of_range("Value must be between " + to_string(lo) + " and " + to_string(hi));
    return v;
}
double readValue(const string& prompt, double lo, double hi) {
    string s = readText(prompt);
    size_t used = 0;
    double v = 0;
    try { v = stod(s, &used); } catch(exception&) { used = 0; }
    if(used != s.size()) throw invalid_argument("Please enter a number");
    if(!(v >= lo && v <= hi))
        throw out_of_range("Value must be between " + num(lo) + " and " + num(hi));
    return v;
}
string readChoice(const string& prompt, const string list[], int n) {
    string s = tidy(readText(prompt));
    if(find(list, list + n, s) == list + n) throw invalid_argument("Invalid choice: " + s);
    return s;
}
string readDate(const string& prompt) {
    string s = readText(prompt);
    int maxDay[13] = {0, 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool ok = (s.size() == 10 && s[4] == '-' && s[7] == '-');
    for(size_t i = 0; ok && i < s.size(); i++)
        if(i != 4 && i != 7 && !isdigit(s[i])) ok = false;
    if(ok) {
        int y = stoi(s.substr(0, 4)), m = stoi(s.substr(5, 2)), d = stoi(s.substr(8, 2));
        ok = (y >= 2000 && y <= 2100 && m >= 1 && m <= 12 && d >= 1 && d <= maxDay[m]);
    }
    if(!ok) throw invalid_argument("Enter a real date as YYYY-MM-DD");
    return s;
}
int indexOf(const string list[], int n, const string& s) { return find(list, list + n, s) - list; }
void deduct(double& stock, double amount) {
    if(amount > stock + EPS)
        throw runtime_error("Not enough stock (available " + num(stock) + ")");
    stock -= amount;
    if(stock < 0) stock = 0;
}
template <class T> T bigger(T a, T b) { return (a > b) ? a : b; }
template <class T> string fileName() { return "records.txt"; }
void report(const string& msg) {
    cout << "Error: " << msg << "\n";
    errors.push_back(msg);
}
class Record {
protected:
    string id;
public:
    Record(const string& i = "") : id(i) {}
    virtual ~Record() {}
    string getId() const { return id; }
    void setId(const string& i) { id = i; }
    virtual void readFields() = 0;
    virtual void display() const = 0;
    virtual string toLine() const = 0;
    virtual void fromLine(const string& line) = 0;
};
class Plot : public Record {
    string name, soil, irrigation;
    double area, usedArea;
public:
    static int count;
    Plot() : Record(), area(0), usedArea(0) { count++; }
    Plot(string i, string n, double a, string s, string irr)
        : Record(i), name(n), soil(s), irrigation(irr), area(a), usedArea(0) { count++; }
    Plot(const Plot& o)
        : Record(o.id), name(o.name), soil(o.soil), irrigation(o.irrigation),
          area(o.area), usedArea(o.usedArea) { count++; }
    ~Plot() { count--; }
    Plot& operator=(const Plot& o) { id = o.id; name = o.name; soil = o.soil; irrigation = o.irrigation; area = o.area; usedArea = o.usedArea; return *this; }
    static int getCount() { return count; }
    string getName() const { return name; }
    string getSoil() const { return soil; }
    double getArea() const { return area; }
    double available() const { return area - usedArea; }
    bool operator<(const Plot& o) const { return area < o.area; }
    void readFields() override {
        string n = readText("Plot name: ");
        double a = readValue("Area in acres (0.1 - 1000): ", 0.1, MAX_AREA);
        if(a < usedArea) throw runtime_error("Area cannot be less than the area already planned");
        string s = readText("Soil type: ");
        string irr = readText("Irrigation source: ");
        name = n; this->area = a; soil = s; irrigation = irr;
    }
    void display() const override {
        cout << id << " | " << name << " | Area " << area << " | Free " << available()
             << " | Soil " << soil << " | Irrigation " << irrigation << "\n";
    }
    string toLine() const override {
        return id + "|" + name + "|" + to_string(area) + "|" + soil + "|" + irrigation + "|" + to_string(usedArea);
    }
    void fromLine(const string& line) override {
        vector<string> f = split(line);
        if(f.size() != 6) throw runtime_error("Bad plot record in file");
        *this = Plot(f[0], f[1], stod(f[2]), f[3], f[4]);
        usedArea = stod(f[5]);
    }
    friend void changeUsed(Plot& p, double delta);
};
int Plot::count = 0;
void changeUsed(Plot& p, double delta) {
    if(p.usedArea + delta > p.area + EPS) throw runtime_error("Not enough free area in the plot");
    p.usedArea += delta;
    if(p.usedArea < 0) p.usedArea = 0;
}
class Crop : public Record {
    string name, season;
    int duration;
    double rate[4];
public:
    Crop() : Record(), duration(0) { for(int i = 0; i < 4; i++) rate[i] = 0; }
    string getName() const { return name; }
    string getSeason() const { return season; }
    double getRate(int i) const { return rate[i]; }
    void readFields() override {
        string n = readText("Crop name: ");
        string s = readChoice("Season (Kharif/Rabi/Summer): ", SEASONS, 3);
        int d = readValue("Duration in days (1 - 365): ", 1, 365);
        double r[4];
        for(int i = 0; i < 4; i++) r[i] = readValue(RATE_TEXT[i] + " (0.1 - 10000): ", 0.1, 10000.0);
        name = n; season = s; duration = d;
        for(int i = 0; i < 4; i++) rate[i] = r[i];
    }
    void display() const override {
        cout << id << " | " << name << " | " << season << " | " << duration << " days | Seed " << rate[0]
             << " | Fert " << rate[1] << " | Pest " << rate[2] << " | Water " << rate[3] << " (per acre)\n";
    }
    string toLine() const override {
        string s = id + "|" + name + "|" + season + "|" + to_string(duration);
        for(int i = 0; i < 4; i++) s += "|" + to_string(rate[i]);
        return s;
    }
    void fromLine(const string& line) override {
        vector<string> f = split(line);
        if(f.size() != 8) throw runtime_error("Bad crop record in file");
        id = f[0]; name = f[1]; season = f[2]; duration = stoi(f[3]);
        for(int i = 0; i < 4; i++) rate[i] = stod(f[4 + i]);
    }
};
class Resource : public Record {
    string type, name;
    double qty, unitCost, minLevel;
public:
    Resource() : Record(), qty(0), unitCost(0), minLevel(0) {}
    string getType() const { return type; }
    double getQty() const { return qty; }
    double getUnitCost() const { return unitCost; }
    double getMin() const { return minLevel; }
    bool isLow() const { return qty <= minLevel; }
    void use(double amount) { deduct(qty, amount); }
    Resource& operator+=(double amount) {
        if(amount <= 0) throw invalid_argument("Quantity must be greater than zero");
        if(qty + amount > MAX_QTY) throw out_of_range("Stock would go above the maximum " + num(MAX_QTY));
        qty += amount;
        return *this;
    }
    void readFields() override;
    void display() const override {
        cout << id << " | " << type << " | " << name << " | Stock " << qty << " | Cost/unit " << unitCost
             << " | Min " << minLevel << (isLow() ? "  [LOW]" : "") << "\n";
    }
    string toLine() const override {
        return id + "|" + type + "|" + name + "|" + to_string(qty) + "|" + to_string(unitCost) + "|" + to_string(minLevel);
    }
    void fromLine(const string& line) override {
        vector<string> f = split(line);
        if(f.size() != 6) throw runtime_error("Bad resource record in file");
        id = f[0]; type = f[1]; name = f[2];
        qty = stod(f[3]); unitCost = stod(f[4]); minLevel = stod(f[5]);
    }
};
class Plan : public Record {
    string plotId, cropId, season, status;
    double area, need[4], cost, paid;
public:
    Plan() : Record(), status("Planned"), area(0), cost(0), paid(0) { for(int i = 0; i < 4; i++) need[i] = 0; }
    string getPlotId() const { return plotId; }
    string getSeason() const { return season; }
    string getStatus() const { return status; }
    double getNeed(int i) const { return need[i]; }
    double getCost() const { return cost; }
    double getPaid() const { return paid; }
    double getDue() const { return cost - paid; }
    void readFields() override;
    void changeStatus(const string& to);
    void pay(double amount) {
        if(status == "Cancelled") throw runtime_error("Cancelled plans cannot be paid");
        if(amount <= 0) throw invalid_argument("Payment must be greater than zero");
        if(amount > getDue() + EPS) throw out_of_range("Payment is more than the outstanding " + num(getDue()));
        paid += amount;
    }
    void display() const override {
        cout << id << " | Plot " << plotId << " | Crop " << cropId << " | " << season << " | " << area
             << " acres | " << status << " | Cost " << cost << " | Paid " << paid << " | Due " << getDue() << "\n";
    }
    string toLine() const override {
        string s = id + "|" + plotId + "|" + cropId + "|" + season + "|" + status + "|" + to_string(area);
        for(int i = 0; i < 4; i++) s += "|" + to_string(need[i]);
        return s + "|" + to_string(cost) + "|" + to_string(paid);
    }
    void fromLine(const string& line) override {
        vector<string> f = split(line);
        if(f.size() != 12) throw runtime_error("Bad plan record in file");
        id = f[0]; plotId = f[1]; cropId = f[2]; season = f[3]; status = f[4]; area = stod(f[5]);
        for(int i = 0; i < 4; i++) need[i] = stod(f[6 + i]);
        cost = stod(f[10]); paid = stod(f[11]);
    }
    double getArea() const { return area; }
};
class Activity : public Record {
    string planId, type, date, status;
    double labour;
public:
    Activity() : Record(), status("Pending"), labour(0) {}
    string getDate() const { return date; }
    string getStatus() const { return status; }
    void readFields() override;
    void complete();
    void cancel() {
        if(status != "Pending") throw runtime_error("Only pending activities can be cancelled");
        status = "Cancelled";
    }
    void display() const override {
        cout << id << " | Plan " << planId << " | " << type << " | " << date << " | Labour " << labour
             << " | " << status << "\n";
    }
    string toLine() const override {
        return id + "|" + planId + "|" + type + "|" + date + "|" + status + "|" + to_string(labour);
    }
    void fromLine(const string& line) override {
        vector<string> f = split(line);
        if(f.size() != 6) throw runtime_error("Bad activity record in file");
        id = f[0]; planId = f[1]; type = f[2]; date = f[3]; status = f[4]; labour = stod(f[5]);
    }
    string getPlanId() const { return planId; }
};
class Yield : public Record {
    string planId;
    double qty, price;
public:
    Yield() : Record(), qty(0), price(0) {}
    string getPlanId() const { return planId; }
    double getQty() const { return qty; }
    double getPrice() const { return price; }
    double revenue() const { return qty * price; }
    void readFields() override;
    void display() const override {
        cout << id << " | Plan " << planId << " | Yield " << qty << " kg | Price " << price
             << " | Revenue " << revenue() << "\n";
    }
    string toLine() const override { return id + "|" + planId + "|" + to_string(qty) + "|" + to_string(price); }
    void fromLine(const string& line) override {
        vector<string> f = split(line);
        if(f.size() != 4) throw runtime_error("Bad yield record in file");
        id = f[0]; planId = f[1]; qty = stod(f[2]); price = stod(f[3]);
    }
};
template <class T>
class Store {
    vector<T*> items;
    set<string> ids;
public:
    ~Store() { clear(); }
    void clear() {
        for(size_t i = 0; i < items.size(); i++) delete items[i];
        items.clear();
        ids.clear();
    }
    void add(T* p) {
        if(ids.count(p->getId())) {
            string id = p->getId();
            delete p;
            throw runtime_error("Duplicate ID rejected: " + id);
        }
        ids.insert(p->getId());
        items.push_back(p);
    }
    T* find(const string& id) {
        for(size_t i = 0; i < items.size(); i++)
            if(items[i]->getId() == id) return items[i];
        return 0;
    }
    vector<T*>& all() { return items; }
    void showAll() {
        if(items.empty()) { cout << "No records available.\n"; return; }
        typename vector<T*>::iterator it;
        for(it = items.begin(); it != items.end(); ++it) (*it)->display();
    }
    void save(const string& file) const {
        ofstream out(file.c_str());
        if(!out) throw runtime_error("Cannot write file " + file);
        for(size_t i = 0; i < items.size(); i++) out << items[i]->toLine() << "\n";
    }
    void load(const string& file) {
        ifstream in(file.c_str());
        if(!in) throw runtime_error("File " + file + " not found");
        clear();
        string line;
        while(getline(in, line)) {
            if(isBlank(line)) continue;
            T* p = new T();
            try { p->fromLine(line); } catch(...) { delete p; throw; }
            add(p);
        }
    }
};
template <> string fileName<Plot>() { return "plots.txt"; }
template <> string fileName<Crop>() { return "crops.txt"; }
template <> string fileName<Resource>() { return "resources.txt"; }
template <> string fileName<Plan>() { return "plans.txt"; }
template <> string fileName<Activity>() { return "activities.txt"; }
template <> string fileName<Yield>() { return "yields.txt"; }
Store<Plot> plots;
Store<Crop> crops;
Store<Resource> resources;
Store<Plan> plans;
Store<Activity> activities;
Store<Yield> yields;
Resource* findByType(const string& type) {
    for(size_t i = 0; i < resources.all().size(); i++)
        if(resources.all()[i]->getType() == type) return resources.all()[i];
    return 0;
}
void Resource::readFields() {
    string t = readChoice("Type (Seed/Fertilizer/Pesticide/Water/Labour): ", RES_TYPES, 5);
    Resource* other = findByType(t);
    if(other != 0 && other->getId() != id)
        throw runtime_error("A " + t + " item already exists (ID " + other->getId() + ")");
    string n = readText("Item name: ");
    double q = readValue("Stock quantity (1 - 100000): ", 1.0, MAX_QTY);
    double c = readValue("Cost per unit (0.01 - 100000): ", 0.01, 100000.0);
    double m = readValue("Minimum stock level (0 - 100000): ", 0.0, MAX_QTY);
    type = t; name = n; qty = q; unitCost = c; minLevel = m;
}
void Plan::readFields() {
    Plot* plot = plots.find(readText("Plot ID: "));
    if(plot == 0) throw runtime_error("Unknown plot ID - plan rejected");
    Crop* crop = crops.find(readText("Crop ID: "));
    if(crop == 0) throw runtime_error("Unknown crop ID - plan rejected");
    string s = readChoice("Season (Kharif/Rabi/Summer): ", SEASONS, 3);
    if(s != crop->getSeason())
        throw runtime_error(crop->getName() + " can only be grown in " + crop->getSeason() + " season");
    double a = readValue("Area to plant in acres: ", 0.1, MAX_AREA);
    if(a > plot->available() + EPS)
        throw runtime_error("Plot has only " + num(plot->available()) + " free acres");
    double n[4], total = 0;
    for(int i = 0; i < 4; i++) {
        n[i] = a * crop->getRate(i);
        Resource* r = findByType(RES_TYPES[i]);
        if(r == 0) throw runtime_error("No " + RES_TYPES[i] + " in inventory");
        if(n[i] > r->getQty() + EPS)
            throw runtime_error("Not enough " + RES_TYPES[i] + ": need " + num(n[i]) + ", have " + num(r->getQty()));
        total += n[i] * r->getUnitCost();
    }
    for(int i = 0; i < 4; i++) { findByType(RES_TYPES[i])->use(n[i]); need[i] = n[i]; }
    changeUsed(*plot, a);
    plotId = plot->getId(); cropId = crop->getId(); season = s;
    area = a; cost = total; paid = 0; status = "Planned";
}
void Plan::changeStatus(const string& to) {
    int from = indexOf(STATUSES, 5, status), dest = indexOf(STATUSES, 5, to);
    if(!MOVES[from][dest]) throw runtime_error("Status cannot change from " + status + " to " + to);
    if(to == "Cancelled") {
        if(paid > 0) throw runtime_error("A plan with payments cannot be cancelled");
        Plot* plot = plots.find(plotId);
        if(plot != 0) changeUsed(*plot, -area);
        for(int i = 0; i < 4; i++) {
            Resource* r = findByType(RES_TYPES[i]);
            if(r != 0) *r += need[i];
        }
        for(size_t i = 0; i < activities.all().size(); i++) {
            Activity* a = activities.all()[i];
            if(a->getPlanId() == id && a->getStatus() == "Pending") a->cancel();
        }
    }
    if(to == "Cancelled") cost = 0;
    status = to;
}
void Activity::readFields() {
    if(status != "Pending") throw runtime_error("Only pending activities can be modified");
    Plan* p = plans.find(readText("Plan ID: "));
    if(p == 0) throw runtime_error("Unknown plan ID - activity rejected");
    if(p->getStatus() == "Cancelled") throw runtime_error("That plan is cancelled");
    string t = readChoice("Activity (Sowing/Irrigation/Fertilizing/Harvesting): ", ACT_TYPES, 4);
    string d = readDate("Date (YYYY-MM-DD): ");
    double l = readValue("Labour needed in man-days (0.5 - 1000): ", 0.5, 1000.0);
    planId = p->getId(); type = t; date = d; labour = l;
}
void Activity::complete() {
    if(status != "Pending") throw runtime_error("Activity is not pending");
    Resource* r = findByType("Labour");
    if(r == 0) throw runtime_error("No Labour in inventory");
    r->use(labour);
    status = "Done";
}
void Yield::readFields() {
    Plan* p = plans.find(readText("Plan ID: "));
    if(p == 0) throw runtime_error("Unknown plan ID - yield rejected");
    if(p->getStatus() != "Harvested") throw runtime_error("Yield can only be recorded for harvested plans");
    double q = readValue("Quantity harvested in kg (0.1 - 100000): ", 0.1, MAX_QTY);
    double pr = readValue("Selling price per kg (0.01 - 10000): ", 0.01, 10000.0);
    planId = p->getId(); qty = q; price = pr;
}
template <class T>
void addRecord(Store<T>& s) {
    T* p = new T();
    try {
        string id = readText("Enter new ID (max 10 characters): ");
        if(id.size() > 10) throw invalid_argument("ID is too long");
        if(s.find(id) != 0) throw runtime_error("Duplicate ID rejected: " + id);
        p->setId(id);
        p->readFields();
        s.add(p);
        recent.push("Added record " + id);
        cout << "Record saved.\n";
    } catch(...) {
        delete p;
        throw;
    }
}
template <class T>
void modifyRecord(Store<T>& s) {
    T* p = s.find(readText("Enter ID to modify: "));
    if(p == 0) throw runtime_error("Record not found");
    T temp(*p);
    temp.readFields();
    *p = temp;
    recent.push("Modified record " + p->getId());
    cout << "Record updated.\n";
}
template <class T>
void searchRecord(Store<T>& s) {
    T* p = s.find(readText("Enter ID to search: "));
    if(p == 0) cout << "Record not found.\n";
    else p->display();
}
template <class T>
void recordMenu(Store<T>& s, const string& title, void (*extra)() = 0, const string& extraName = "") {
    while(true) {
        try {
            cout << "\n--- " << title << " ---\n1. Add\n2. Modify\n3. Search\n4. Display all\n";
            if(extra != 0) cout << "5. " << extraName << "\n";
            cout << "0. Back\n";
            int c = readValue("Choice: ", 0, (extra != 0) ? 5 : 4);
            if(c == 0) return;
            else if(c == 1) addRecord(s);
            else if(c == 2) modifyRecord(s);
            else if(c == 3) searchRecord(s);
            else if(c == 4) s.showAll();
            else extra();
        } catch(exception& e) {
            report(e.what());
        }
    }
}
template <class T>
void saveStore(Store<T>& s) {
    try { s.save(fileName<T>()); } catch(exception& e) { report(e.what()); }
}
template <class T>
void loadStore(Store<T>& s) {
    try { s.load(fileName<T>()); }
    catch(exception& e) { cout << "Note: " << e.what() << " - starting with empty data.\n"; s.clear(); }
}
bool byArea(Plot* a, Plot* b) { return *a < *b; }
bool byPlotName(Plot* a, Plot* b) { return a->getName() < b->getName(); }
bool byCropName(Crop* a, Crop* b) { return a->getName() < b->getName(); }
bool bySeason(Crop* a, Crop* b) { return a->getSeason() < b->getSeason(); }
bool byDate(Activity* a, Activity* b) { return a->getDate() < b->getDate(); }
bool isPending(Activity* a) { return a->getStatus() == "Pending"; }
void plotTools() {
    cout << "1. Sort by area  2. Sort by name  3. Filter by soil  4. Count plots\n";
    int c = readValue("Choice: ", 1, 4);
    vector<Plot*> v = plots.all();
    if(c == 4) { cout << "Total plots: " << Plot::getCount() << "\n"; return; }
    if(v.empty()) { cout << "No records available.\n"; return; }
    if(c == 3) {
        string soil = tidy(readText("Soil type: "));
        int found = 0;
        for(size_t i = 0; i < v.size(); i++)
            if(tidy(v[i]->getSoil()) == soil) { v[i]->display(); found++; }
        if(found == 0) cout << "No matching plots.\n";
    } else {
        bool (*cmp)(Plot*, Plot*) = (c == 1) ? byArea : byPlotName;
        sort(v.begin(), v.end(), cmp);
        for(size_t i = 0; i < v.size(); i++) v[i]->display();
    }
}
void cropTools() {
    cout << "1. Sort by name  2. Sort by season  3. Filter by season\n";
    int c = readValue("Choice: ", 1, 3);
    vector<Crop*> v = crops.all();
    if(v.empty()) { cout << "No records available.\n"; return; }
    if(c == 3) {
        string s = readChoice("Season (Kharif/Rabi/Summer): ", SEASONS, 3);
        int found = 0;
        for(size_t i = 0; i < v.size(); i++)
            if(v[i]->getSeason() == s) { v[i]->display(); found++; }
        if(found == 0) cout << "No matching crops.\n";
    } else {
        bool (*cmp)(Crop*, Crop*) = (c == 1) ? byCropName : bySeason;
        sort(v.begin(), v.end(), cmp);
        for(size_t i = 0; i < v.size(); i++) v[i]->display();
    }
}
void addStock() {
    Resource* r = resources.find(readText("Resource ID: "));
    if(r == 0) throw runtime_error("Resource not found");
    *r += readValue("Quantity to add: ", 0.0, MAX_QTY);
    cout << "Stock updated. New stock: " << r->getQty() << "\n";
}
void activityTools() {
    cout << "1. Sort by date  2. Filter by status  3. Cancel pending  4. Process pending (date order)\n";
    int c = readValue("Choice: ", 1, 4);
    vector<Activity*> v = activities.all();
    if(c == 3) {
        Activity* a = activities.find(readText("Activity ID: "));
        if(a == 0) throw runtime_error("Activity not found");
        a->cancel();
        cout << "Activity cancelled.\n";
    } else if(v.empty()) {
        cout << "No records available.\n";
    } else if(c == 1) {
        sort(v.begin(), v.end(), byDate);
        for(size_t i = 0; i < v.size(); i++) v[i]->display();
    } else if(c == 2) {
        string st = readChoice("Status (Pending/Done/Cancelled): ", ACT_STATUS, 3);
        int found = 0;
        for(size_t i = 0; i < v.size(); i++)
            if(v[i]->getStatus() == st) { v[i]->display(); found++; }
        if(found == 0) cout << "No matching activities.\n";
    } else {
        stable_sort(v.begin(), v.end(), byDate);
        queue<Activity*> q;
        for(size_t i = 0; i < v.size(); i++)
            if(isPending(v[i])) q.push(v[i]);
        if(q.empty()) { cout << "No pending activities.\n"; return; }
        while(!q.empty()) {
            Activity* a = q.front();
            q.pop();
            try {
                a->complete();
                cout << a->getId() << " completed (" << a->getDate() << ")\n";
            } catch(exception& e) {
                cout << a->getId() << " skipped: " << e.what() << "\n";
            }
        }
    }
}
Plan* needPlan() {
    Plan* p = plans.find(readText("Plan ID: "));
    if(p == 0) throw runtime_error("Plan not found");
    return p;
}
void planMenu() {
    while(true) {
        try {
            cout << "\n--- Crop Plans ---\n1. Create plan\n2. Search plan\n3. Display all\n"
                 << "4. Update status\n5. Cancel plan\n6. Record payment\n7. Filter by status\n0. Back\n";
            int c = readValue("Choice: ", 0, 7);
            if(c == 0) return;
            else if(c == 1) addRecord(plans);
            else if(c == 2) searchRecord(plans);
            else if(c == 3) plans.showAll();
            else if(c == 4) {
                Plan* p = needPlan();
                p->changeStatus(readChoice("New status (Planned/Sown/Growing/Harvested/Cancelled): ", STATUSES, 5));
                cout << "Status updated.\n";
            } else if(c == 5) {
                needPlan()->changeStatus("Cancelled");
                cout << "Plan cancelled. Area and stock restored.\n";
            } else if(c == 6) {
                Plan* p = needPlan();
                p->pay(readValue("Amount paid: ", 0.0, MAX_MONEY));
                cout << "Payment recorded. Outstanding: " << p->getDue() << "\n";
            } else {
                string st = readChoice("Status (Planned/Sown/Growing/Harvested/Cancelled): ", STATUSES, 5);
                int found = 0;
                for(size_t i = 0; i < plans.all().size(); i++)
                    if(plans.all()[i]->getStatus() == st) { plans.all()[i]->display(); found++; }
                if(found == 0) cout << "No matching plans.\n";
            }
        } catch(exception& e) {
            report(e.what());
        }
    }
}
double planCost(const Plan* p) { return p->getCost(); }
double planPaid(const Plan* p) { return p->getPaid(); }
double planDue(const Plan* p) { return p->getDue(); }
double sumPlans(const vector<Plan*>& v, size_t i, double (*f)(const Plan*)) {
    if(i == v.size()) return 0;
    return f(v[i]) + sumPlans(v, i + 1, f);
}
void seasonReport() {
    string s = readChoice("Season (Kharif/Rabi/Summer): ", SEASONS, 3);
    int c = readValue("Total of: 1. Cost  2. Paid  3. Outstanding: ", 1, 3);
    double (*f)(const Plan*) = planCost;
    if(c == 2) f = planPaid;
    if(c == 3) f = planDue;
    vector<Plan*> v;
    for(size_t i = 0; i < plans.all().size(); i++) {
        Plan* p = plans.all()[i];
        if(p->getSeason() == s && p->getStatus() != "Cancelled") { v.push_back(p); p->display(); }
    }
    if(v.empty()) { cout << "No matching records.\n"; return; }
    cout << "Total = " << sumPlans(v, 0, f) << "\n";
}
void statusSummary() {
    map<string, int> countBy;
    for(size_t i = 0; i < plans.all().size(); i++) countBy[plans.all()[i]->getStatus()]++;
    if(countBy.empty()) { cout << "No records available.\n"; return; }
    map<string, int>::iterator it;
    for(it = countBy.begin(); it != countBy.end(); ++it) cout << it->first << ": " << it->second << " plan(s)\n";
}
void usageReport() {
    double use[3][4] = {};
    int used = 0;
    for(size_t i = 0; i < plans.all().size(); i++) {
        Plan* p = plans.all()[i];
        if(p->getStatus() == "Cancelled") continue;
        int r = indexOf(SEASONS, 3, p->getSeason());
        for(int c = 0; c < 4; c++) use[r][c] += p->getNeed(c);
        used++;
    }
    if(used == 0) { cout << "No matching records.\n"; return; }
    cout << left << setw(10) << "Season";
    for(int c = 0; c < 4; c++) cout << setw(13) << RES_TYPES[c];
    cout << "\n";
    for(int r = 0; r < 3; r++) {
        cout << setw(10) << SEASONS[r];
        for(int c = 0; c < 4; c++) cout << setw(13) << use[r][c];
        cout << "\n";
    }
}
void dateReport() {
    string from = readDate("From date (YYYY-MM-DD): ");
    string to = readDate("To date (YYYY-MM-DD): ");
    if(to < from) throw runtime_error("End date is before start date");
    int found = 0;
    for(size_t i = 0; i < activities.all().size(); i++) {
        Activity* a = activities.all()[i];
        if(a->getDate() >= from && a->getDate() <= to) { a->display(); found++; }
    }
    if(found == 0) cout << "No matching records.\n";
}
void productivityReport() {
    int n = static_cast<int>(plots.all().size());
    if(n == 0) { cout << "No records available.\n"; return; }
    double* prod = new double[n];
    for(int i = 0; i < n; i++) {
        double kg = 0;
        for(size_t j = 0; j < yields.all().size(); j++) {
            Yield* y = yields.all()[j];
            Plan* p = plans.find(y->getPlanId());
            if(p != 0 && p->getPlotId() == plots.all()[i]->getId()) kg += y->getQty();
        }
        *(prod + i) = kg / plots.all()[i]->getArea();
    }
    for(int i = 0; i < n; i++)
        cout << "Plot " << plots.all()[i]->getId() << ": " << *(prod + i) << " kg per acre\n";
    double* best = max_element(prod, prod + n);
    if(*best > 0) cout << "Most productive plot: " << plots.all()[best - prod]->getId() << "\n";
    else cout << "No yield recorded yet.\n";
    delete[] prod;
    vector<Plan*> live;
    for(size_t i = 0; i < plans.all().size(); i++)
        if(plans.all()[i]->getStatus() != "Cancelled") live.push_back(plans.all()[i]);
    double revenue = 0;
    for(size_t i = 0; i < yields.all().size(); i++) revenue += yields.all()[i]->revenue();
    cout << "Total input cost: " << sumPlans(live, 0, planCost) << " | Total revenue: " << revenue << "\n";
}
void lowStockReport() {
    int found = 0;
    for(size_t i = 0; i < resources.all().size(); i++) {
        Resource* r = resources.all()[i];
        if(r->isLow()) {
            r->display();
            cout << "   Below minimum by " << bigger(0.0, r->getMin() - r->getQty()) << "\n";
            found++;
        }
    }
    if(found == 0) cout << "No low-stock items.\n";
}
void pendingReport() {
    vector<Activity*>& v = activities.all();
    int n = count_if(v.begin(), v.end(), isPending);
    if(n == 0) { cout << "No pending activities.\n"; return; }
    cout << n << " pending activit" << (n == 1 ? "y" : "ies") << ":\n";
    vector<Activity*>::iterator it = find_if(v.begin(), v.end(), isPending);
    for(; it != v.end(); ++it)
        if(isPending(*it)) (*it)->display();
}
void historyReport() {
    stack<string> copy = recent;
    cout << "Recent actions (latest first):\n";
    if(copy.empty()) cout << "  none\n";
    for(int i = 0; i < 5 && !copy.empty(); i++) { cout << "  " << copy.top() << "\n"; copy.pop(); }
    cout << "Errors in this session:\n";
    if(errors.empty()) cout << "  none\n";
    list<string>::iterator it;
    for(it = errors.begin(); it != errors.end(); ++it) cout << "  " << *it << "\n";
}
void reportMenu() {
    while(true) {
        try {
            cout << "\n--- Reports ---\n1. Season cost report\n2. Plans by status\n3. Input usage by season\n"
                 << "4. Activities by date range\n5. Plot productivity and totals\n6. Low-stock items\n"
                 << "7. Pending activities\n8. Recent actions and errors\n0. Back\n";
            int c = readValue("Choice: ", 0, 8);
            if(c == 0) return;
            else if(c == 1) seasonReport();
            else if(c == 2) statusSummary();
            else if(c == 3) usageReport();
            else if(c == 4) dateReport();
            else if(c == 5) productivityReport();
            else if(c == 6) lowStockReport();
            else if(c == 7) pendingReport();
            else historyReport();
        } catch(exception& e) {
            report(e.what());
        }
    }
}
struct YieldRec {
    char id[12];
    char planId[12];
    double qty;
    double price;
};
void binaryCheck() {
    vector<Yield*>& v = yields.all();
    if(v.empty()) { cout << "No yield records to write.\n"; return; }
    ofstream out("yields.dat", ios::binary);
    if(!out) throw runtime_error("Cannot write yields.dat");
    for(size_t i = 0; i < v.size(); i++) {
        YieldRec r = {};
        strncpy(r.id, v[i]->getId().c_str(), 11);
        strncpy(r.planId, v[i]->getPlanId().c_str(), 11);
        r.qty = v[i]->getQty();
        r.price = v[i]->getPrice();
        out.write((char*)&r, sizeof(r));
    }
    out.close();
    ifstream in("yields.dat", ios::binary);
    if(!in) throw runtime_error("Cannot read yields.dat");
    YieldRec r;
    size_t i = 0;
    int bad = 0;
    while(in.read((char*)&r, sizeof(r))) {
        if(i >= v.size() || string(r.id) != v[i]->getId() || string(r.planId) != v[i]->getPlanId() ||
            fabs(r.qty - v[i]->getQty()) > EPS || fabs(r.price - v[i]->getPrice()) > EPS)
            bad++;
        i++;
    }
    cout << i << " record(s) written and read back from yields.dat. ";
    cout << (bad == 0 && i == v.size() ? "All fields match.\n" : "Some fields do not match!\n");
}
void saveAll() {
    saveStore(plots); saveStore(crops); saveStore(resources);
    saveStore(plans); saveStore(activities); saveStore(yields);
}
void loadAll() {
    loadStore(plots); loadStore(crops); loadStore(resources);
    loadStore(plans); loadStore(activities); loadStore(yields);
}
int main() {
    cout << fixed << setprecision(2);
    cout << "=== Smart Farm Crop Planning & Resource Management System ===\n";
    loadAll();
    while(true) {
        try {
            cout << "\n===== MAIN MENU =====\n1. Farm plots\n2. Crop catalogue\n3. Crop plans\n"
                 << "4. Inventory (seed, fertilizer, pesticide, water, labour)\n5. Farm activities\n"
                 << "6. Yield records\n7. Reports\n8. Binary file check\n0. Save and exit\n";
            int c = readValue("Choice: ", 0, 8);
            if(c == 0) break;
            else if(c == 1) recordMenu(plots, "Farm Plots", plotTools, "Sort / filter / count");
            else if(c == 2) recordMenu(crops, "Crop Catalogue", cropTools, "Sort / filter");
            else if(c == 3) planMenu();
            else if(c == 4) recordMenu(resources, "Inventory", addStock, "Add stock");
            else if(c == 5) recordMenu(activities, "Farm Activities", activityTools, "Sort / filter / cancel / process");
            else if(c == 6) recordMenu(yields, "Yield Records");
            else if(c == 7) reportMenu();
            else binaryCheck();
        } catch(exception& e) {
            report(e.what());
        }
    }
    saveAll();
    cout << "Records saved. Goodbye!\n";
    return 0;
}
