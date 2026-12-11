#include <iostream>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <queue>
#include <stack>
#include <string>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <stdexcept>
#include <memory>
#include <sstream>
using namespace std;
string readText(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) throw runtime_error("Input ended.");
    return line;
}
template <typename T>
T readNumber(const string& prompt) {
    istringstream in(readText(prompt));
    T value;
    char extra;
    if (!(in >> value) || (in >> extra)) throw invalid_argument("Please enter a valid number.");
    return value;
}
int readInt(const string& prompt) { return readNumber<int>(prompt); }
float readFloat(const string& prompt) { return readNumber<float>(prompt); }
void requirePositive(double value, const string& field, bool allowZero = false) {
    if (allowZero ? value < 0 : value <= 0)
        throw invalid_argument(field + (allowZero ? " cannot be negative." : " must be positive."));
}
template <typename T>
void writeValue(ofstream& out, const T& value) {
    out.write(reinterpret_cast<const char*>(&value), sizeof(T));
}
template <typename T>
void readValue(ifstream& in, T& value) {
    in.read(reinterpret_cast<char*>(&value), sizeof(T));
    if (!in) throw runtime_error("Binary file read failed.");
}
void writeString(ofstream& out, const string& s) {
    size_t n = s.size();
    writeValue(out, n); out.write(s.data(), n);
}
string readString(ifstream& in) {
    size_t n;
    readValue(in, n);
    if (n > 100000) throw runtime_error("Corrupt string length in file.");
    string s(n, ' ');
    in.read(&s[0], n);
    return s;
}
struct Date {
    int day = 1, month = 1, year = 2000;
    bool isValid() const {
        if (year < 1900 || month < 1 || month > 12 || day < 1) return false;
        int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        bool leap = (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
        int maxDay = (month == 2 && leap) ? 29 : days[month - 1];
        return day <= maxDay;
    }
    bool isBefore(const Date& other) const {
        return year * 10000 + month * 100 + day <
               other.year * 10000 + other.month * 100 + other.day;
    }
    string toString() const {
        ostringstream out;
        out << setfill('0') << setw(2) << day << "-" << setw(2) << month << "-" << year;
        return out.str();
    }
    void save(ofstream& out) const { writeValue(out, day); writeValue(out, month); writeValue(out, year); }
    void load(ifstream& in) { readValue(in, day); readValue(in, month); readValue(in, year); }
};
Date readDate(const string& prompt) {
    istringstream in(readText(prompt + " (DD MM YYYY): "));
    Date d;
    if (!(in >> d.day >> d.month >> d.year) || !d.isValid())
        throw invalid_argument("Invalid date. Enter a real date as DD MM YYYY.");
    return d;
}
class Plot {
    int plotId = 0;
    float area = 0;
    string soilType, irrigationSource;
    bool availability = true;
public:
    Plot() = default;
    Plot(int id, float a, string soil, string irrigation)
        : plotId(id), area(a), soilType(soil), irrigationSource(irrigation) {
        if (id <= 0 || a <= 0 || soil.empty() || irrigation.empty()) throw invalid_argument("Invalid plot details.");
    }
    int getId() const { return plotId; }
    float getArea() const { return area; }
    bool isAvailable() const { return availability; }
    void modify(float a, const string& soil, const string& irrigation) {
        requirePositive(a, "Plot area");
        if (soil.empty() || irrigation.empty()) throw invalid_argument("Plot field is empty.");
        area = a; soilType = soil; irrigationSource = irrigation;
    }
    void setAvailable(bool value) { availability = value; }
    void display(ostream& os = cout) const {
        os << "Plot " << plotId << " | " << area << " acres | Soil: " << soilType
           << " | Irrigation: " << irrigationSource
           << " | " << (availability ? "Available" : "Occupied") << '\n';
    }
    void save(ofstream& out) const {
        writeValue(out, plotId); writeValue(out, area);
        writeString(out, soilType); writeString(out, irrigationSource); writeValue(out, availability);
    }
    void load(ifstream& in) {
        readValue(in, plotId); readValue(in, area);
        soilType = readString(in); irrigationSource = readString(in); readValue(in, availability);
    }
    friend ostream& operator<<(ostream& os, const Plot& p) {
        return os << "Plot " << p.plotId << " (" << p.area << " acres)";
    }
};
class Crop {
    int cropId = 0, duration = 0;
    string cropName, season, recommendedInputs;
    float seedRate = 0, waterRequirement = 0;
public:
    Crop() = default;
    Crop(int id, string name, string s, int d, float seed, float water, string inputs)
        : cropId(id), duration(d), cropName(name), season(s),
          recommendedInputs(inputs), seedRate(seed), waterRequirement(water) {
        if (id <= 0 || name.empty() || s.empty() || d <= 0 || seed <= 0 || water <= 0)
            throw invalid_argument("Invalid crop details.");
    }
    int getId() const { return cropId; }
    string getName() const { return cropName; }
    string getSeason() const { return season; }
    void modify(string name, string s, int d, float seed, float water, string inputs) {
        Crop test(cropId, name, s, d, seed, water, inputs);
        *this = test;
    }
    void display(ostream& os = cout) const {
        os << "Crop " << cropId << " | " << cropName << " | " << season << " | "
           << duration << " days | Seed/acre: " << seedRate << " | Water/acre: "
           << waterRequirement << " | Inputs: " << recommendedInputs << '\n';
    }
    void save(ofstream& out) const {
        writeValue(out, cropId); writeValue(out, duration);
        writeString(out, cropName); writeString(out, season); writeString(out, recommendedInputs);
        writeValue(out, seedRate); writeValue(out, waterRequirement);
    }
    void load(ifstream& in) {
        readValue(in, cropId); readValue(in, duration);
        cropName = readString(in); season = readString(in); recommendedInputs = readString(in);
        readValue(in, seedRate); readValue(in, waterRequirement);
    }
};
class Resource {
    int resourceId = 0;
    string resourceName, resourceType;
    float quantity = 0, unitCost = 0;
public:
    Resource() = default;
    Resource(int id, string name, string type, float q, float cost)
        : resourceId(id), resourceName(name), resourceType(type), quantity(q), unitCost(cost) {
        if (id <= 0 || name.empty() || type.empty() || q < 0 || cost < 0)
            throw invalid_argument("Invalid resource details.");
    }
    int getId() const { return resourceId; }
    string getName() const { return resourceName; }
    float getQuantity() const { return quantity; }
    bool checkAvailability(float required) const { return quantity >= required; }
    void updateStock(float change) {
        if (quantity + change < 0) throw invalid_argument("Insufficient stock. Nothing was changed.");
        quantity += change;
    }
    void display(ostream& os = cout) const {
        os << "Resource " << resourceId << " | " << resourceName << " | " << resourceType
           << " | Stock: " << quantity << " | Unit cost: Rs." << unitCost << '\n';
    }
    void save(ofstream& out) const {
        writeValue(out, resourceId); writeString(out, resourceName); writeString(out, resourceType);
        writeValue(out, quantity); writeValue(out, unitCost);
    }
    void load(ifstream& in) {
        readValue(in, resourceId); resourceName = readString(in); resourceType = readString(in);
        readValue(in, quantity); readValue(in, unitCost);
    }
    bool operator<(const Resource& other) const { return quantity < other.quantity; }
};
class CropResourceRequirement {
    int requirementId = 0, cropId = 0, resourceId = 0;
    float requiredQuantity = 0;
public:
    CropResourceRequirement() = default;
    CropResourceRequirement(int id, int c, int r, float q)
        : requirementId(id), cropId(c), resourceId(r), requiredQuantity(q) {
        if (id <= 0 || c <= 0 || r <= 0 || q <= 0) throw invalid_argument("Invalid crop-resource requirement.");
    }
    int getId() const { return requirementId; }
    int getCropId() const { return cropId; }
    int getResourceId() const { return resourceId; }
    float calculateRequirement(float area) const { return requiredQuantity * area; }
    void display(ostream& os = cout) const {
        os << "Requirement " << requirementId << " | Crop " << cropId
           << " | Resource " << resourceId << " | Quantity/acre: " << requiredQuantity << '\n';
    }
    void save(ofstream& out) const {
        writeValue(out, requirementId); writeValue(out, cropId);
        writeValue(out, resourceId); writeValue(out, requiredQuantity);
    }
    void load(ifstream& in) {
        readValue(in, requirementId); readValue(in, cropId);
        readValue(in, resourceId); readValue(in, requiredQuantity);
    }
};
class Activity {
    int activityId = 0, planId = 0;
    string activityType;
    Date activityDate;
    string status = "Pending";
public:
    Activity() = default;
    Activity(int id, int p, string type, Date date)
        : activityId(id), planId(p), activityType(type), activityDate(date) {
        if (id <= 0 || p <= 0 || type.empty() || !date.isValid()) throw invalid_argument("Invalid activity details.");
    }
    int getId() const { return activityId; }
    string getStatus() const { return status; }
    void modify(string type, Date date) {
        if (type.empty() || !date.isValid()) throw invalid_argument("Invalid activity details.");
        activityType = type; activityDate = date;
    }
    void markCompleted() {
        if (status != "Pending") throw invalid_argument("Activity is already completed.");
        status = "Completed";
    }
    void display(ostream& os = cout) const {
        os << "Activity " << activityId << " | Plan " << planId << " | " << activityType
           << " | " << activityDate.toString() << " | " << status << '\n';
    }
    void save(ofstream& out) const {
        writeValue(out, activityId); writeValue(out, planId);
        writeString(out, activityType); activityDate.save(out); writeString(out, status);
    }
    void load(ifstream& in) {
        readValue(in, activityId); readValue(in, planId);
        activityType = readString(in); activityDate.load(in); status = readString(in);
    }
};
class YieldRecord {
    int recordId = 0, planId = 0;
    float yieldQuantity = 0, inputCost = 0, productivity = 0, amountPaid = 0;
public:
    YieldRecord() = default;
    YieldRecord(int id, int p, float y, float cost, float area)
        : recordId(id), planId(p), yieldQuantity(y), inputCost(cost) {
        if (id <= 0 || p <= 0 || y < 0 || cost < 0) throw invalid_argument("Invalid yield record.");
        requirePositive(area, "Cultivated area");
        productivity = yieldQuantity / area;
    }
    int getId() const { return recordId; }
    float getYield() const { return yieldQuantity; }
    float getCost() const { return inputCost; }
    float getOutstanding() const { return inputCost - amountPaid; }
    void recordPartialPayment(float amount) {
        requirePositive(amount, "Payment");
        if (amountPaid + amount > inputCost) throw invalid_argument("Payment is more than the outstanding cost.");
        amountPaid += amount;
    }
    void display(ostream& os = cout) const {
        os << "Yield " << recordId << " | Plan " << planId << " | Yield: " << yieldQuantity
           << " kg | Cost: Rs." << inputCost << " | " << productivity << " kg/acre"
           << " | Paid: Rs." << amountPaid << " | Outstanding: Rs." << getOutstanding() << '\n';
    }
    void save(ofstream& out) const {
        writeValue(out, recordId); writeValue(out, planId); writeValue(out, yieldQuantity);
        writeValue(out, inputCost); writeValue(out, productivity); writeValue(out, amountPaid);
    }
    void load(ifstream& in) {
        readValue(in, recordId); readValue(in, planId); readValue(in, yieldQuantity);
        readValue(in, inputCost); readValue(in, productivity); readValue(in, amountPaid);
    }
};
class CropPlan {
    int planId = 0, plotId = 0, cropId = 0;
    string season;
    float cultivatedArea = 0;
    Date startDate, endDate;
    string status = "Planned";
public:
    CropPlan() = default;
    CropPlan(int id, int p, int c, string s, float area, Date start, Date end)
        : planId(id), plotId(p), cropId(c), season(s),
          cultivatedArea(area), startDate(start), endDate(end) {
        if (id <= 0 || p <= 0 || c <= 0 || s.empty() || area <= 0 || !start.isValid() || !end.isValid())
            throw invalid_argument("Invalid crop plan details.");
        if (end.isBefore(start)) throw invalid_argument("End date cannot be before start date.");
    }
    int getId() const { return planId; }
    int getPlotId() const { return plotId; }
    int getCropId() const { return cropId; }
    float getArea() const { return cultivatedArea; }
    string getStatus() const { return status; }
    void validateSeason(const Crop& crop) const {
        if (season != crop.getSeason()) throw invalid_argument("Crop season does not match plan season.");
    }
    void validateArea(const Plot& plot) const {
        if (!plot.isAvailable()) throw invalid_argument("Plot is not available.");
        if (cultivatedArea > plot.getArea()) throw invalid_argument("Plan area is larger than the plot.");
    }
    void cancel() {
        if (status != "Planned") throw invalid_argument("Only a planned crop plan can be cancelled.");
        status = "Cancelled";
    }
    void display(ostream& os = cout) const {
        os << "Plan " << planId << " | Plot " << plotId << " | Crop " << cropId << " | " << season
           << " | Area: " << cultivatedArea << " | " << startDate.toString() << " to "
           << endDate.toString() << " | " << status << '\n';
    }
    void save(ofstream& out) const {
        writeValue(out, planId); writeValue(out, plotId); writeValue(out, cropId);
        writeString(out, season); writeValue(out, cultivatedArea);
        startDate.save(out); endDate.save(out); writeString(out, status);
    }
    void load(ifstream& in) {
        readValue(in, planId); readValue(in, plotId); readValue(in, cropId);
        season = readString(in); readValue(in, cultivatedArea);
        startDate.load(in); endDate.load(in); status = readString(in);
    }
};
class Report {
public:
    virtual void generate() const = 0;
    virtual ~Report() = default;
};
class YieldReport : public Report {
    float totalYield;
public:
    explicit YieldReport(float y) : totalYield(y) {}
    void generate() const override { cout << "Total yield = " << totalYield << " kg\n"; }
};
class CostReport : public Report {
    float totalCost;
public:
    explicit CostReport(float c) : totalCost(c) {}
    void generate() const override { cout << "Total input cost = Rs." << totalCost << '\n'; }
};
template <typename T>
int searchById(const vector<T>& data, int id) {
    for (int i = 0; i < (int)data.size(); i++)
        if (data[i].getId() == id) return i;
    return -1;
}
template <typename T>
int findIndex(const vector<T>& data, int id, const string& name) {
    int i = searchById(data, id);
    if (i < 0) throw invalid_argument(name + " not found.");
    return i;
}
template <typename T>
void ensureUnique(const vector<T>& data, int id, const string& name) {
    if (id <= 0) throw invalid_argument(name + " ID must be positive.");
    if (searchById(data, id) != -1) throw invalid_argument("Duplicate " + name + " ID.");
}
template <typename T>
void displayAll(const vector<T>& data, const string& name) {
    if (data.empty()) { cout << "No " << name << " available.\n"; return; }
    for (const auto& item : data) item.display();
}
template <typename T>
void searchAndShow(const vector<T>& data, const string& name) {
    int i = searchById(data, readInt(name + " ID: "));
    if (i < 0) cout << name << " not found.\n"; else data[i].display();
}
template <typename T>
void saveList(ofstream& out, const vector<T>& data) {
    size_t n = data.size();
    writeValue(out, n);
    for (const auto& item : data) item.save(out);
}
template <typename T>
void loadList(ifstream& in, vector<T>& data) {
    size_t n;
    readValue(in, n);
    if (n > 100000) throw runtime_error("Corrupt record count in file.");
    data.clear();
    for (size_t i = 0; i < n; i++) {
        T item;
        item.load(in);
        data.push_back(item);
    }
}
template <typename T>
class RecordCounter {
public:
    static size_t count(const vector<T>& records) { return records.size(); }
};
template <>
class RecordCounter<Plot> {
public:
    static size_t count(const vector<Plot>& records) {
        size_t available = 0;
        for (const auto& p : records) if (p.isAvailable()) available++;
        return available;
    }
};
using ReportFunction = void (*)(const vector<YieldRecord>&);
void printYieldReport(const vector<YieldRecord>& records) {
    float total = 0;
    for (const auto& r : records) total += r.getYield();
    cout << "[Function pointer] Total yield = " << total << " kg\n";
}
void printCostReport(const vector<YieldRecord>& records) {
    float total = 0;
    for (const auto& r : records) total += r.getCost();
    cout << "[Function pointer] Total cost = Rs." << total << '\n';
}
class Farm {
    int farmId = 0;
    string farmName, location;
    vector<Plot> plots;
    vector<Crop> crops;
    vector<Resource> resources;
    vector<CropPlan> plans;
    vector<CropResourceRequirement> requirements;
    vector<Activity> activities;
    vector<YieldRecord> yields;
    list<string> recentActions;
    set<string> seasons;
    map<int, string> plotStatus;
    queue<int> activityQueue;
    stack<int> planHistory;
    static int farmCount;
    void log(const string& message) {
        recentActions.push_back(message);
        if (recentActions.size() > 20) recentActions.pop_front();
    }
    float recursiveYield(size_t index) const {
        if (index >= yields.size()) return 0;
        return yields[index].getYield() + recursiveYield(index + 1);
    }
    bool resourcesAvailable(int cropId, float area) const {
        for (const auto& req : requirements) {
            if (req.getCropId() != cropId) continue;
            int ri = searchById(resources, req.getResourceId());
            if (ri < 0 || !resources[ri].checkAvailability(req.calculateRequirement(area))) return false;
        }
        return true;
    }
    void changeStock(int cropId, float area, int direction) {
        for (const auto& req : requirements) {
            int ri = searchById(resources, req.getResourceId());
            if (req.getCropId() == cropId && ri >= 0)
                resources[ri].updateStock(direction * req.calculateRequirement(area));
        }
    }
    void rebuildStlData() {
        seasons.clear(); plotStatus.clear();
        activityQueue = queue<int>(); planHistory = stack<int>();
        for (const auto& c : crops) seasons.insert(c.getSeason());
        for (const auto& p : plots) plotStatus[p.getId()] = p.isAvailable() ? "Available" : "Occupied";
        for (const auto& a : activities) if (a.getStatus() == "Pending") activityQueue.push(a.getId());
        for (const auto& p : plans) planHistory.push(p.getId());
    }
public:
    Farm(int id, string name, string loc) : farmId(id), farmName(name), location(loc) {
        if (id <= 0 || name.empty() || loc.empty()) throw invalid_argument("Invalid farm details.");
        farmCount++;
    }
    Farm(const Farm& other)
        : farmId(other.farmId), farmName(other.farmName), location(other.location),
          plots(other.plots), crops(other.crops), resources(other.resources),
          plans(other.plans), requirements(other.requirements),
          activities(other.activities), yields(other.yields) {
        rebuildStlData();
        farmCount++;
    }
    ~Farm() { farmCount--; }
    static int getFarmCount() { return farmCount; }
    void modifyFarm(const string& newName, const string& newLocation) {
        if (newName.empty() || newLocation.empty()) throw invalid_argument("Farm fields cannot be empty.");
        this->farmName = newName;
        this->location = newLocation;
    }
    void displayFarm(bool showCounts = true) const {
        cout << "\nFarm ID: " << farmId << "\nName: " << farmName << "\nLocation: " << location << '\n';
        if (showCounts)
            cout << "Plots: " << plots.size() << " | Crops: " << crops.size()
                 << " | Resources: " << resources.size() << '\n';
    }
    void searchFarm() const {
        if (readInt("Farm ID: ") != farmId) cout << "Farm not found.\n";
        else displayFarm();
    }
    void changeFarmDetails() {
        string name = readText("Farm name: "); string loc = readText("Farm location: ");
        modifyFarm(name, loc);
    }
    void addPlot() {
        int id = readInt("Plot ID: ");
        ensureUnique(plots, id, "Plot");
        float area = readFloat("Area (acres): "); string soil = readText("Soil type: ");
        string irrigation = readText("Irrigation source: ");
        plots.emplace_back(id, area, soil, irrigation);
        plotStatus[id] = "Available";
        log("Added plot " + to_string(id));
        cout << "Plot saved.\n";
    }
    void modifyPlot() {
        int i = findIndex(plots, readInt("Plot ID to modify: "), "Plot");
        float area = readFloat("New area: "); string soil = readText("New soil type: ");
        string irrigation = readText("New irrigation source: ");
        plots[i].modify(area, soil, irrigation);
        cout << "Plot modified.\n";
    }
    void updatePlotAvailability() {
        int i = findIndex(plots, readInt("Plot ID: "), "Plot");
        bool value = readInt("Set available? (1 = yes, 0 = no): ") == 1;
        plots[i].setAvailable(value);
        plotStatus[plots[i].getId()] = value ? "Available" : "Occupied";
    }
    void addCrop() {
        int id = readInt("Crop ID: ");
        ensureUnique(crops, id, "Crop");
        string name = readText("Crop name: "); string season = readText("Season: ");
        int duration = readInt("Duration (days): "); float seed = readFloat("Seed rate per acre: ");
        float water = readFloat("Water requirement per acre: ");
        string inputs = readText("Recommended inputs: ");
        crops.emplace_back(id, name, season, duration, seed, water, inputs);
        seasons.insert(season);
        log("Added crop " + name);
        cout << "Crop saved.\n";
    }
    void addCropWithRethrow() {
        try { addCrop(); }
        catch (const invalid_argument&) {
            cout << "Crop was not saved because of invalid data.\n";
            throw;
        }
    }
    void modifyCrop() {
        int i = findIndex(crops, readInt("Crop ID to modify: "), "Crop");
        string name = readText("New crop name: "); string season = readText("New season: ");
        int duration = readInt("Duration (days): "); float seed = readFloat("Seed rate per acre: ");
        float water = readFloat("Water requirement per acre: ");
        string inputs = readText("Recommended inputs: ");
        crops[i].modify(name, season, duration, seed, water, inputs);
        seasons.insert(season);
        cout << "Crop modified.\n";
    }
    void addResource() {
        int id = readInt("Resource ID: ");
        ensureUnique(resources, id, "Resource");
        string name = readText("Resource name: ");
        string type = readText("Type (Seed/Fertilizer/Pesticide/Water/Labour): ");
        float quantity = readFloat("Quantity: "); float cost = readFloat("Unit cost: ");
        resources.emplace_back(id, name, type, quantity, cost);
        log("Added resource " + name);
        cout << "Resource saved.\n";
    }
    void updateStock() {
        int i = findIndex(resources, readInt("Resource ID: "), "Resource");
        resources[i].updateStock(readFloat("Stock change (+ to add, - to remove): "));
        cout << "Stock updated.\n";
    }
    void checkAvailability() const {
        int i = findIndex(resources, readInt("Resource ID: "), "Resource");
        float required = readFloat("Required quantity: ");
        requirePositive(required, "Required quantity", true);
        cout << (resources[i].checkAvailability(required) ? "Sufficient stock.\n" : "Insufficient stock.\n");
    }
    void addRequirement() {
        int id = readInt("Requirement ID: ");
        ensureUnique(requirements, id, "Requirement");
        int cropId = readInt("Crop ID: ");
        findIndex(crops, cropId, "Crop");
        int resId = readInt("Resource ID: ");
        findIndex(resources, resId, "Resource");
        float quantity = readFloat("Required quantity per acre: ");
        requirements.emplace_back(id, cropId, resId, quantity);
        cout << "Requirement saved.\n";
    }
    void createPlan() {
        int id = readInt("Plan ID: ");
        ensureUnique(plans, id, "Plan");
        int pi = findIndex(plots, readInt("Plot ID: "), "Plot");
        int ci = findIndex(crops, readInt("Crop ID: "), "Crop");
        string season = readText("Season: "); float area = readFloat("Cultivated area (acres): ");
        Date start = readDate("Start date"); Date end = readDate("End date");
        CropPlan plan(id, plots[pi].getId(), crops[ci].getId(), season, area, start, end);
        plan.validateSeason(crops[ci]);
        plan.validateArea(plots[pi]);
        if (!resourcesAvailable(crops[ci].getId(), area)) throw invalid_argument("Not enough resources for this crop plan.");
        changeStock(crops[ci].getId(), area, -1);
        plans.push_back(plan);
        plots[pi].setAvailable(false);
        plotStatus[plots[pi].getId()] = "Occupied";
        planHistory.push(id);
        log("Created plan " + to_string(id));
        cout << plots[pi] << " is now occupied. Crop plan created.\n";
    }
    void cancelPlan() {
        int pi = findIndex(plans, readInt("Plan ID to cancel: "), "Crop plan");
        plans[pi].cancel();
        int plotPos = searchById(plots, plans[pi].getPlotId());
        if (plotPos >= 0) {
            plots[plotPos].setAvailable(true);
            plotStatus[plots[plotPos].getId()] = "Available";
        }
        changeStock(plans[pi].getCropId(), plans[pi].getArea(), +1);
        log("Cancelled plan " + to_string(plans[pi].getId()));
        cout << "Plan cancelled and resources restored.\n";
    }
    void filterPlansByStatus() const {
        string wanted = readText("Enter plan status (Planned/Cancelled): ");
        bool found = false;
        for (const auto& p : plans)
            if (p.getStatus() == wanted) { p.display(); found = true; }
        if (!found) cout << "No plans match this status.\n";
    }
    void addActivity() {
        int id = readInt("Activity ID: ");
        ensureUnique(activities, id, "Activity");
        int planId = readInt("Crop plan ID: "); findIndex(plans, planId, "Crop plan");
        string type = readText("Activity type: "); Date date = readDate("Activity date");
        activities.emplace_back(id, planId, type, date);
        activityQueue.push(id);
        log("Scheduled activity " + to_string(id));
        cout << "Activity saved.\n";
    }
    void modifyActivity() {
        int i = findIndex(activities, readInt("Activity ID: "), "Activity");
        string type = readText("New activity type: "); Date date = readDate("New activity date");
        activities[i].modify(type, date);
        cout << "Activity modified.\n";
    }
    void updateActivityStatus() {
        int i = findIndex(activities, readInt("Activity ID: "), "Activity");
        activities[i].markCompleted();
        cout << "Activity marked as completed.\n";
    }
    void processActivityQueue() {
        if (activityQueue.empty()) { cout << "No queued activities.\n"; return; }
        cout << "Processing activities in the order they were added:\n";
        while (!activityQueue.empty()) { cout << "Processed activity " << activityQueue.front() << '\n'; activityQueue.pop(); }
    }
    void addYieldRecord() {
        int id = readInt("Yield record ID: ");
        ensureUnique(yields, id, "Yield record");
        int pi = findIndex(plans, readInt("Crop plan ID: "), "Crop plan");
        float quantity = readFloat("Yield quantity (kg): "); float cost = readFloat("Input cost (Rs.): ");
        yields.emplace_back(id, plans[pi].getId(), quantity, cost, plans[pi].getArea());
        cout << "Yield record saved.\n";
    }
    void recordPayment() {
        int i = findIndex(yields, readInt("Yield record ID: "), "Yield record");
        yields[i].recordPartialPayment(readFloat("Payment amount: "));
        cout << "Payment recorded. Outstanding: Rs." << yields[i].getOutstanding() << '\n';
    }
    void generateYieldReport() const {
        if (yields.empty()) { cout << "No yield records available.\n"; return; }
        float totalYield = 0, totalCost = 0;
        for (const auto& y : yields) { y.display(); totalYield += y.getYield(); totalCost += y.getCost(); }
        cout << "Total yield (using recursion): " << recursiveYield(0) << " kg\n";
        vector<unique_ptr<Report>> reports;
        reports.push_back(make_unique<YieldReport>(totalYield));
        reports.push_back(make_unique<CostReport>(totalCost));
        for (const auto& r : reports) r->generate();
    }
    void sortPlotsByArea() {
        sort(plots.begin(), plots.end(),
             [](const Plot& a, const Plot& b) { return a.getArea() < b.getArea(); });
        cout << "Plots sorted by area (smallest first):\n";
        displayAll(plots, "plots");
    }
    void lowStockReport() const {
        bool found = false;
        for (const auto& r : resources)
            if (r.getQuantity() < 10) { r.display(); found = true; }
        if (!found) cout << "No low-stock resources.\n";
        if (!resources.empty())
            cout << "Lowest stock overall: " << min_element(resources.begin(), resources.end())->getName() << '\n';
    }
    void showSTLSummary() const {
        cout << "Available plots (specialized template): " << RecordCounter<Plot>::count(plots)
             << "\nTotal crops (general template): " << RecordCounter<Crop>::count(crops)
             << "\nDifferent seasons (set): " << seasons.size()
             << "\nPlot status entries (map): " << plotStatus.size()
             << "\nPlans in history (stack): " << planHistory.size()
             << " | latest plan ID: " << (planHistory.empty() ? 0 : planHistory.top())
             << "\nActivities waiting (queue): " << activityQueue.size() << "\nRecent actions (list):\n";
        for (const auto& s : recentActions) cout << " - " << s << '\n';
        int pending = count_if(activities.begin(), activities.end(),
                               [](const Activity& a) { return a.getStatus() == "Pending"; });
        cout << "Pending activities (count_if): " << pending << '\n';
        ReportFunction chosen = printYieldReport;
        chosen(yields);
        chosen = printCostReport;
        chosen(yields);
    }
    void saveText() const {
        ofstream out("smart_farm.txt");
        if (!out) throw runtime_error("Cannot open smart_farm.txt for writing.");
        out << "Farm " << farmId << ": " << farmName << ", " << location << "\n\n";
        out << "--- Plots ---\n"; for (const auto& x : plots) x.display(out);
        out << "--- Crops ---\n"; for (const auto& x : crops) x.display(out);
        out << "--- Resources ---\n"; for (const auto& x : resources) x.display(out);
        out << "--- Requirements ---\n"; for (const auto& x : requirements) x.display(out);
        out << "--- Plans ---\n"; for (const auto& x : plans) x.display(out);
        out << "--- Activities ---\n"; for (const auto& x : activities) x.display(out);
        out << "--- Yields ---\n"; for (const auto& x : yields) x.display(out);
        cout << "Text report saved to smart_farm.txt\n";
    }
    void saveBinary() const {
        ofstream out("smart_farm.bin", ios::binary);
        if (!out) throw runtime_error("Cannot open smart_farm.bin for writing.");
        writeValue(out, farmId); writeString(out, farmName); writeString(out, location);
        saveList(out, plots); saveList(out, crops);
        saveList(out, resources); saveList(out, requirements);
        saveList(out, plans); saveList(out, activities);
        saveList(out, yields);
        cout << "Data saved to smart_farm.bin\n";
    }
    void loadBinary() {
        ifstream in("smart_farm.bin", ios::binary);
        if (!in) throw runtime_error("File smart_farm.bin not found. Save first (option 35).");
        readValue(in, farmId); farmName = readString(in); location = readString(in);
        loadList(in, plots); loadList(in, crops);
        loadList(in, resources); loadList(in, requirements);
        loadList(in, plans); loadList(in, activities);
        loadList(in, yields);
        rebuildStlData();
        cout << "Data loaded successfully.\n";
    }
    void saveAll() const { saveText(); saveBinary(); }
    void showMenu() const {
        cout << "\n========== SMART FARM: " << farmName << " ==========\n"
             << " 1/2 Add or modify farm   3 Search farm     4 Display farm\n"
             << " 5 Add plot   6 Modify plot   7 Search plot   8 Display plots   9 Plot availability\n"
             << "10 Add crop  11 Modify crop  12 Search crop  13 Display crops\n"
             << "14 Add resource  15 Update stock  16 Check stock  17 Display resources\n"
             << "18 Add requirement  19 Display requirements\n"
             << "20 Create plan  21 Display plans  22 Cancel plan  33 Filter plans by status\n"
             << "23 Add activity  24 Modify activity  25 Complete activity  26 Display activities\n"
             << "27 Process activity queue\n"
             << "28 Add yield  29 Yield/cost report  30 Record payment\n"
             << "31 Low-stock report  32 Sort plots by area  34 STL summary\n"
             << "35 Save files  36 Load binary file  37 Class counts   0 Save and exit\n";
    }
    void menu() {
        int choice = -1;
        while (choice != 0 && !cin.eof()) {
            showMenu();
            try {
                choice = readInt("Choice: ");
                switch (choice) {
                    case 1: case 2: changeFarmDetails(); break; case 3: searchFarm(); break;
                    case 4: displayFarm(); break; case 5: addPlot(); break;
                    case 6: modifyPlot(); break; case 7: searchAndShow(plots, "Plot"); break;
                    case 8: displayAll(plots, "plots"); break; case 9: updatePlotAvailability(); break;
                    case 10: addCropWithRethrow(); break; case 11: modifyCrop(); break;
                    case 12: searchAndShow(crops, "Crop"); break; case 13: displayAll(crops, "crops"); break;
                    case 14: addResource(); break; case 15: updateStock(); break;
                    case 16: checkAvailability(); break; case 17: displayAll(resources, "resources"); break;
                    case 18: addRequirement(); break; case 19: displayAll(requirements, "requirements"); break;
                    case 20: createPlan(); break; case 21: displayAll(plans, "crop plans"); break;
                    case 22: cancelPlan(); break; case 23: addActivity(); break;
                    case 24: modifyActivity(); break; case 25: updateActivityStatus(); break;
                    case 26: displayAll(activities, "activities"); break; case 27: processActivityQueue(); break;
                    case 28: addYieldRecord(); break; case 29: generateYieldReport(); break;
                    case 30: recordPayment(); break; case 31: lowStockReport(); break;
                    case 32: sortPlotsByArea(); break; case 33: filterPlansByStatus(); break;
                    case 34: showSTLSummary(); break; case 35: saveAll(); break;
                    case 36: loadBinary(); break;
                    case 37:
                        cout << "Active Farm objects: " << getFarmCount() << '\n'
                             << "Plots: " << plots.size() << ", Crops: " << crops.size()
                             << ", Resources: " << resources.size() << '\n';
                        break;
                    case 0: saveAll(); cout << "Saved. Goodbye!\n"; break;
                    default: cout << "Invalid option. Choose a number from the menu.\n";
                }
            }
            catch (const invalid_argument& e) { cout << "Input error: " << e.what() << '\n'; }
            catch (const exception& e) { cout << "System error: " << e.what() << '\n'; }
        }
    }
};
int Farm::farmCount = 0;
int main() {
    try {
        Farm farm(1, "Green Valley Farm", "Tamil Nadu");
        farm.displayFarm();
        farm.menu();
    } catch (const exception& e) {
        cerr << "Fatal error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
