#include <iostream>
#include <vector>
#include <string>
#include <limits>
using namespace std;
class Plot {
private:
    int plotId;
    float area;
    string soilType, irrigationSource;
    bool availability;
public:
    Plot(int id, float a, string soil, string irrigation)
    : plotId(id), area(a), soilType(soil),
    irrigationSource(irrigation), availability(true) {}
    int getPlotId() const { 
	return plotId; 
	}
    void displayPlot() const {
	cout << "\nPlot ID: " << plotId<< "\nArea: " << area << " acres"<< "\nSoil Type: " << soilType<< "\nIrrigation Source: " << irrigationSource<< "\nAvailability: "
	<< (availability ? "Available" : "Not Available")<< "\n";
    }
};
class Crop {
private:
    int cropId;
    string cropName, season;
    int duration;
    float seedRate, waterRequirement;
    string recommendedInputs;
public:
    Crop(int id, string name, string s, int d, float seed,
    float water, string inputs)
    : cropId(id), cropName(name), season(s), duration(d),
    seedRate(seed), waterRequirement(water), recommendedInputs(inputs) {}
    int getCropId() const { return cropId; }
    void displayCrop() const {
	cout << "\nCrop ID: " << cropId<< "\nCrop Name: " << cropName<< "\nSeason: " << season<< "\nDuration: " << duration << " days"<< "\nSeed Rate: " << seedRate
    << "\nWater Requirement: " << waterRequirement<< "\nRecommended Inputs: " << recommendedInputs << "\n";
    }
};
class Farm {
private:
    int farmId;
    string farmName, location;
    vector<Plot> plots;
    vector<Crop> crops;
public:
    Farm(int id, string name, string loc)
    : farmId(id), farmName(name), location(loc) {}
    void displayFarm() const {
    cout << "\n========== FARM DETAILS ==========\n"<< "Farm ID: " << farmId<< "\nFarm Name: " << farmName<< "\nLocation: " << location << "\n";
    }
	void addPlot() {
    int id;
    float area;
    string soil, irrigation;
    cout << "\nEnter Plot ID: ";
    if (!(cin >> id) || id <= 0) {
    cout << "Invalid Plot ID.\n";
    return;
    }
	for (const Plot& p : plots) {
    if (p.getPlotId() == id) {
    cout << "Plot ID already exists.\n";
    return;
    }
    }
	cout << "Enter Plot Area (acres): ";
    if (!(cin >> area) || area <= 0) {
    cout << "Area must be greater than zero.\n";
    return;
    }
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Soil Type: ";
    getline(cin, soil);
    cout << "Enter Irrigation Source: ";
    getline(cin, irrigation);
	if (soil.empty() || irrigation.empty()) {
    cout << "Required fields cannot be empty.\n";
    return;
    }
	plots.emplace_back(id, area, soil, irrigation);
    cout << "Plot added successfully.\n";
    }
	void displayPlots() const {
	if (plots.empty()) {
	cout << "\nNo plot records available.\n";
	return;
	}
    for (const Plot& p : plots) p.displayPlot();
    }
	void searchPlot() const {
    int id;
    cout << "\nEnter Plot ID to search: ";
    if (!(cin >> id)) {
    cout << "Invalid Plot ID.\n";
    return;
    }
    for (const Plot& p : plots) {
    if (p.getPlotId() == id) {
    cout << "\nPlot found.\n";
    p.displayPlot();
    return;
    }
    }
    cout << "Plot not found.\n";
    }void addCrop() {
    int id, duration;
    float seedRate, waterRequirement;
    string name, season, inputs;
	cout << "\nEnter Crop ID: ";
	if (!(cin >> id) || id <= 0) {
    cout << "Invalid Crop ID.\n";
    return;
    }
    for (const Crop& c : crops) {
    if (c.getCropId() == id) {
    cout << "Crop ID already exists.\n";
    return;
    }
	}
int main() {
    Farm farm(1, "Green Valley Farm", "Coimbatore");
    int choice;
	do {
    cout << "\n===== SMART FARM MANAGEMENT SYSTEM =====\n"<< "1. Display Farm Details\n"<< "2. Add Plot\n"<< "3. Display Plots\n"<< "4. Search Plot\n"
    << "5. Add Crop\n"<< "6. Display Crops\n"<< "7. Search Crop\n"<< "0. Exit\n"<< "Enter your choice: ";
	if (!(cin >> choice)) {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Please enter a valid number.\n";
    continue;
    }
	switch (choice) {
    case 1: farm.displayFarm(); break;
    case 2: farm.addPlot(); break;
    case 3: farm.displayPlots(); break;
    case 4: farm.searchPlot(); break;
    case 5: farm.addCrop(); break;
    case 6: farm.displayCrops(); break;
    case 7: farm.searchCrop(); break;
    case 0: cout << "Exiting Smart Farm Management System.\n"; break;
    default: cout << "Invalid menu option. Try again.\n";
    }
    } while (choice != 0);

    return 0;
}

