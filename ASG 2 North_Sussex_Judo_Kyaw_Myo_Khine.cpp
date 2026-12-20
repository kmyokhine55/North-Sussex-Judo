#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>

using namespace std;

// Client rules and fixed monthly calculation values.
const int WEEKS_PER_MONTH = 4;
const int MAX_COACHING_HOURS = 5;
const double PRIVATE_TUITION_RATE = 9.50;
const double COMPETITION_FEE = 22.00;

// Stores the weekly fee and competition permission for each training plan.
struct TrainingPlan {
    string name;
    int sessionsPerWeek;
    double weeklyFee;
    bool canCompete;
};

// Stores the published upper limit for each competition weight category.
struct WeightCategory {
    string name;
    double upperLimit;
    bool heavyweight;
};

const TrainingPlan trainingPlans[3] = {
    {"Beginner", 2, 25.00, false},
    {"Intermediate", 3, 30.00, true},
    {"Elite", 5, 35.00, true}
};

const WeightCategory weightCategories[6] = {
    {"Heavyweight", 100.0, true},
    {"Light-Heavyweight", 100.0, false},
    {"Middleweight", 90.0, false},
    {"Light-Middleweight", 81.0, false},
    {"Lightweight", 73.0, false},
    {"Flyweight", 66.0, false}
};

// Keeps one athlete record and its monthly cost calculations together.
class Athlete {
private:
    string name;
    int planIndex;
    double currentWeight;
    int categoryIndex;
    int competitions;
    int coachingHoursPerWeek;

public:
    Athlete() {
        name = "";
        planIndex = 0;
        currentWeight = 0.0;
        categoryIndex = 0;
        competitions = 0;
        coachingHoursPerWeek = 0;
    }

    Athlete(string athleteName, int plan, double weight, int category,
            int competitionCount, int coachingHours) {
        name = athleteName;
        planIndex = plan;
        currentWeight = weight;
        categoryIndex = category;
        competitions = competitionCount;
        coachingHoursPerWeek = coachingHours;
    }

    string getName() const {
        return name;
    }

    double getWeight() const {
        return currentWeight;
    }

    double getTrainingCost() const {
        return trainingPlans[planIndex].weeklyFee * WEEKS_PER_MONTH;
    }

    double getCoachingCost() const {
        return coachingHoursPerWeek * PRIVATE_TUITION_RATE * WEEKS_PER_MONTH;
    }

    double getCompetitionCost() const {
        return competitions * COMPETITION_FEE;
    }

    double getTotalCost() const {
        return getTrainingCost() + getCoachingCost() + getCompetitionCost();
    }

    void displaySummary(int number) const {
        cout << number << ". " << name
             << " | " << trainingPlans[planIndex].name
             << " | " << fixed << setprecision(2)
             << currentWeight << " kg"
             << " | Monthly total: GBP " << getTotalCost() << "\n";
    }

    void displayBill() const {
        cout << "\n========== MONTHLY ATHLETE BILL ==========\n";
        cout << "Athlete name: " << name << "\n";
        cout << "Training plan: " << trainingPlans[planIndex].name
             << " (" << trainingPlans[planIndex].sessionsPerWeek
             << " sessions per week)\n";
        cout << "Training fee for four weeks: GBP "
             << getTrainingCost() << "\n";
        cout << "Private coaching: " << coachingHoursPerWeek
             << " hour(s) per week; monthly cost: GBP "
             << getCoachingCost() << "\n";
        cout << "Competitions entered: " << competitions
             << "; competition cost: GBP "
             << getCompetitionCost() << "\n";
        cout << "------------------------------------------\n";
        cout << "Total monthly cost: GBP " << getTotalCost() << "\n";
        cout << "Competition weight category: "
             << weightCategories[categoryIndex].name << "\n";

        if (weightCategories[categoryIndex].heavyweight) {
            if (currentWeight > 100.0) {
                cout << "Weight status: Suitable for the Heavyweight category.\n";
            } else {
                cout << "Weight status: The selected category is for athletes over "
                     << "100 kg. Current weight is below this threshold.\n";
            }
        } else if (currentWeight <= weightCategories[categoryIndex].upperLimit) {
            cout << "Weight status: Within the selected category's upper weight limit.\n";
        } else {
            double difference =
                currentWeight - weightCategories[categoryIndex].upperLimit;
            cout << "Weight status: " << difference
                 << " kg above the selected category's upper limit.\n";
        }

        cout << "==========================================\n";
    }
};

// Reads a whole number and repeats the prompt when the input is invalid.
int readInteger(const string& prompt, int minimumValue) {
    int value;

    while (true) {
        cout << prompt;
        if (cin >> value && value >= minimumValue) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input. Please enter a whole number of at least "
             << minimumValue << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Accepts only a positive numeric weight.
double readPositiveWeight(const string& prompt) {
    double value;

    while (true) {
        cout << prompt;
        if (cin >> value && value > 0.0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid weight. Please enter a number greater than zero.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readAthleteName() {
    string value;

    while (true) {
        cout << "Enter athlete name: ";
        getline(cin, value);

        if (value.find_first_not_of(" \t") != string::npos) {
            return value;
        }

        cout << "Name cannot be empty. Please try again.\n";
    }
}

int chooseTrainingPlan() {
    cout << "\nSelect a training plan:\n";
    for (int i = 0; i < 3; i++) {
        cout << i + 1 << ". " << trainingPlans[i].name
             << " - " << trainingPlans[i].sessionsPerWeek
             << " sessions per week - GBP "
             << fixed << setprecision(2)
             << trainingPlans[i].weeklyFee << " per week\n";
    }

    int choice = readInteger("Enter plan number (1-3): ", 1);
    while (choice > 3) {
        cout << "Please choose 1, 2 or 3.\n";
        choice = readInteger("Enter plan number (1-3): ", 1);
    }
    return choice - 1;
}

int chooseWeightCategory() {
    cout << "\nSelect a competition weight category:\n";
    for (int i = 0; i < 6; i++) {
        cout << i + 1 << ". " << weightCategories[i].name;
        if (weightCategories[i].heavyweight) {
            cout << " - over 100 kg\n";
        } else {
            cout << " - upper limit " << weightCategories[i].upperLimit
                 << " kg\n";
        }
    }

    int choice = readInteger("Enter category number (1-6): ", 1);
    while (choice > 6) {
        cout << "Please choose a number from 1 to 6.\n";
        choice = readInteger("Enter category number (1-6): ", 1);
    }
    return choice - 1;
}

// Collects and validates details before adding a new athlete to the vector.
void registerAthlete(vector<Athlete>& athletes) {
    cout << "\n========== REGISTER NEW ATHLETE ==========\n";

    string name = readAthleteName();
    int plan = chooseTrainingPlan();
    double weight = readPositiveWeight("Enter current weight in kg: ");
    int category = chooseWeightCategory();

    int competitions = 0;
    if (trainingPlans[plan].canCompete) {
        competitions = readInteger(
            "Enter competitions entered this month: ", 0);
    } else {
        cout << "Beginner athletes cannot enter competitions. "
             << "Competition count is set to zero.\n";
    }

    int coachingHours = readInteger(
        "Enter private coaching hours per week (0-5): ", 0);
    while (coachingHours > MAX_COACHING_HOURS) {
        cout << "The maximum is five private coaching hours per week.\n";
        coachingHours = readInteger(
            "Enter private coaching hours per week (0-5): ", 0);
    }

    athletes.push_back(Athlete(name, plan, weight, category,
                               competitions, coachingHours));

    cout << "\nAthlete registered successfully.\n";
    athletes.back().displayBill();
}

void displayAllAthletes(const vector<Athlete>& athletes) {
    if (athletes.empty()) {
        cout << "\nNo athletes have been registered yet.\n";
        return;
    }

    cout << "\n========== REGISTERED ATHLETES ==========\n";
    for (size_t i = 0; i < athletes.size(); i++) {
        athletes[i].displaySummary(static_cast<int>(i + 1));
    }
}

void displaySelectedBill(const vector<Athlete>& athletes) {
    if (athletes.empty()) {
        cout << "\nThere are no athlete records to display.\n";
        return;
    }

    displayAllAthletes(athletes);
    int choice = readInteger("Enter athlete number to view the bill: ", 1);

    while (choice > static_cast<int>(athletes.size())) {
        cout << "That athlete number does not exist. Please try again.\n";
        choice = readInteger("Enter athlete number: ", 1);
    }

    athletes[choice - 1].displayBill();
}

// Partitions athlete records around the last weight value as the pivot.
int partitionByWeight(vector<Athlete>& athletes, int low, int high) {
    double pivot = athletes[high].getWeight();
    int smallerIndex = low - 1;

    for (int currentIndex = low; currentIndex < high; currentIndex++) {
        if (athletes[currentIndex].getWeight() <= pivot) {
            smallerIndex++;
            swap(athletes[smallerIndex], athletes[currentIndex]);
        }
    }

    swap(athletes[smallerIndex + 1], athletes[high]);
    return smallerIndex + 1;
}

// Recursively sorts the two sections on either side of the pivot.
void quickSortByWeight(vector<Athlete>& athletes, int low, int high) {
    if (low < high) {
        int pivotIndex = partitionByWeight(athletes, low, high);
        quickSortByWeight(athletes, low, pivotIndex - 1);
        quickSortByWeight(athletes, pivotIndex + 1, high);
    }
}

void sortAthletesByWeight(vector<Athlete>& athletes) {
    if (athletes.size() < 2) {
        cout << "\nAt least two athlete records are needed for sorting.\n";
        return;
    }

    quickSortByWeight(athletes, 0, static_cast<int>(athletes.size()) - 1);
    cout << "\nAthletes sorted by current weight in ascending order.\n";
    displayAllAthletes(athletes);
}

void displayMenu() {
    cout << "\n==========================================\n";
    cout << "       NORTH SUSSEX JUDO SYSTEM\n";
    cout << "==========================================\n";
    cout << "1. Register a new athlete\n";
    cout << "2. View all athletes\n";
    cout << "3. View an athlete's monthly bill\n";
    cout << "4. Sort athletes by current weight\n";
    cout << "0. Exit\n";
    cout << "==========================================\n";
}

// Main menu loop keeps the application available until the user exits.
int main() {
    vector<Athlete> athletes;
    int choice;

    cout << fixed << setprecision(2);
    cout << "Welcome to the North Sussex Judo Monthly Fee System.\n";

    do {
        displayMenu();
        choice = readInteger("Choose an option: ", 0);

        switch (choice) {
            case 1:
                registerAthlete(athletes);
                break;
            case 2:
                displayAllAthletes(athletes);
                break;
            case 3:
                displaySelectedBill(athletes);
                break;
            case 4:
                sortAthletesByWeight(athletes);
                break;
            case 0:
                cout << "\nThank you. The program has ended safely.\n";
                break;
            default:
                cout << "Invalid menu option. Please choose 0 to 4.\n";
        }
    } while (choice != 0);

    return 0;
}