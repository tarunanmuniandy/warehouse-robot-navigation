// Task 2: Robot Assignment Module
// Data Structure: Circular Queue (Array-based)

#include <iostream>
#include <string>
using namespace std;

const int MAX_ROBOTS = 10;
const int MAX_HISTORY = 100;

// Stores info about each robot
struct Robot {
    int robotID;
    string robotName;
    string status;       // "Available", "Busy", or "Maintenance"
    string currentTask;
    int totalTasksDone;
};

// Keeps a record of each task assignment
struct AssignmentRecord {
    int robotID;
    string robotName;
    string taskName;
};

// Circular queue to manage robot assignment rotation
class CircularRobotQueue {
private:
    Robot robots[MAX_ROBOTS];
    int size;        // total number of robots added
    int current;     // points to the next robot to assign

    AssignmentRecord history[MAX_HISTORY];
    int historyCount;

public:
    CircularRobotQueue() {
        size = 0;
        current = 0;
        historyCount = 0;
    }

    bool isEmpty() {
        if (size == 0)
            return true;
        return false;
    }

    bool isFull() {
        if (size == MAX_ROBOTS)
            return true;
        return false;
    }

    // Add a new robot to the system
    void addRobot(int id, string name) {
        for (int i = 0; i < size; i++) {
            if (robots[i].robotID == id) {
                cout << "Error: Robot ID " << id << " already exists." << endl;
                return;
            }
        }

        if (isFull()) {
            cout << "System is full. Cannot add more robots." << endl;
            return;
        }

        robots[size].robotID = id;
        robots[size].robotName = name;
        robots[size].status = "Available";
        robots[size].currentTask = "None";
        robots[size].totalTasksDone = 0;
        size++;

        cout << "Robot added: " << name << " (ID: " << id << ")" << endl;
    }

    // Assign a task to the next available robot using circular rotation
    void assignTask(string taskName) {
        if (isEmpty()) {
            cout << "No robots in the system." << endl;
            return;
        }

        int checked = 0;

        while (checked < size) {
            if (robots[current].status == "Available") {
                // Assign the task
                robots[current].status = "Busy";
                robots[current].currentTask = taskName;
                robots[current].totalTasksDone++;

                cout << "Task \"" << taskName << "\" assigned to: "
                     << robots[current].robotName
                     << " (ID: " << robots[current].robotID << ")" << endl;

                // Save to history
                if (historyCount < MAX_HISTORY) {
                    history[historyCount].robotID = robots[current].robotID;
                    history[historyCount].robotName = robots[current].robotName;
                    history[historyCount].taskName = taskName;
                    historyCount++;
                }

                // Move to next robot in circular order
                current = (current + 1) % size;
                return;
            } else {
                // Skip robots that are Busy or under Maintenance
                cout << "Skipping Robot " << robots[current].robotName
                     << " (Status: " << robots[current].status << ")" << endl;
                current = (current + 1) % size;
                checked++;
            }
        }

        cout << "No available robots. Task \"" << taskName << "\" could not be assigned." << endl;
    }

    // Mark a robot's task as done, set it back to Available
    void completeTask(int robotID) {
        for (int i = 0; i < size; i++) {
            if (robots[i].robotID == robotID) {
                if (robots[i].status == "Busy") {
                    cout << "Robot " << robots[i].robotName
                         << " completed task: " << robots[i].currentTask << endl;
                    robots[i].status = "Available";
                    robots[i].currentTask = "None";
                } else {
                    cout << "Robot " << robots[i].robotName
                         << " is not currently busy." << endl;
                }
                return;
            }
        }
        cout << "Robot ID " << robotID << " not found." << endl;
    }

    // Put a robot under maintenance (will be skipped during assignment)
    void setMaintenance(int robotID) {
        for (int i = 0; i < size; i++) {
            if (robots[i].robotID == robotID) {
                robots[i].status = "Maintenance";
                robots[i].currentTask = "Under Maintenance";
                cout << "Robot " << robots[i].robotName
                     << " is now under maintenance." << endl;
                return;
            }
        }
        cout << "Robot ID " << robotID << " not found." << endl;
    }

    // Bring a robot back to Available
    void setAvailable(int robotID) {
        for (int i = 0; i < size; i++) {
            if (robots[i].robotID == robotID) {
                if (robots[i].status == "Busy") {
                    cout << "Robot " << robots[i].robotName
                         << " is busy. Complete its task first." << endl;
                    return;
                }
                robots[i].status = "Available";
                robots[i].currentTask = "None";
                cout << "Robot " << robots[i].robotName
                     << " is now available." << endl;
                return;
            }
        }
        cout << "Robot ID " << robotID << " not found." << endl;
    }

    // Show all robots and their current status
    void displayAllRobots() {
        if (isEmpty()) {
            cout << "No robots in the system." << endl;
            return;
        }

        cout << "\n===== Robot Status Overview =====" << endl;
        cout << "Total Robots: " << size << endl;
        cout << "---------------------------------" << endl;

        for (int i = 0; i < size; i++) {
            cout << "Robot ID    : " << robots[i].robotID << endl;
            cout << "Name        : " << robots[i].robotName << endl;
            cout << "Status      : " << robots[i].status << endl;
            cout << "Current Task: " << robots[i].currentTask << endl;
            cout << "Tasks Done  : " << robots[i].totalTasksDone << endl;
            if (i == current)
                cout << ">>> Next in assignment rotation <<<" << endl;
            cout << "---------------------------------" << endl;
        }
    }

    // Show the full task assignment log
    void displayHistory() {
        if (historyCount == 0) {
            cout << "No assignments made yet." << endl;
            return;
        }

        cout << "\n===== Task Assignment History =====" << endl;
        for (int i = 0; i < historyCount; i++) {
            cout << i + 1 << ". Task: \"" << history[i].taskName
                 << "\" --> Robot " << history[i].robotName
                 << " (ID: " << history[i].robotID << ")" << endl;
        }
        cout << "===================================" << endl;
    }
};


void runRobotAssignmentModule() {
    CircularRobotQueue robotQueue;
    int choice;

    cout << "\n=========================================" << endl;
    cout << "   TASK 2: ROBOT ASSIGNMENT MODULE       " << endl;
    cout << "   Data Structure: Circular Queue         " << endl;
    cout << "=========================================\n" << endl;

    do {
        cout << "--- Robot Assignment Menu ---" << endl;
        cout << "1. Add a robot" << endl;
        cout << "2. Assign task to next available robot" << endl;
        cout << "3. Mark robot task as complete" << endl;
        cout << "4. Set robot to Maintenance" << endl;
        cout << "5. Set robot back to Available" << endl;
        cout << "6. View all robots and status" << endl;
        cout << "7. View task assignment history" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        cout << endl;

        if (choice == 1) {
            int id;
            string name;
            cout << "Enter Robot ID: ";
            cin >> id;
            cout << "Enter Robot Name: ";
            cin >> name;
            robotQueue.addRobot(id, name);

        } else if (choice == 2) {
            string task;
            cout << "Enter Task Name: ";
            cin.ignore();
            getline(cin, task);
            robotQueue.assignTask(task);

        } else if (choice == 3) {
            int id;
            cout << "Enter Robot ID that completed its task: ";
            cin >> id;
            robotQueue.completeTask(id);

        } else if (choice == 4) {
            int id;
            cout << "Enter Robot ID to set to Maintenance: ";
            cin >> id;
            robotQueue.setMaintenance(id);

        } else if (choice == 5) {
            int id;
            cout << "Enter Robot ID to set back to Available: ";
            cin >> id;
            robotQueue.setAvailable(id);

        } else if (choice == 6) {
            robotQueue.displayAllRobots();

        } else if (choice == 7) {
            robotQueue.displayHistory();

        } else if (choice != 0) {
            cout << "Invalid choice. Please try again." << endl;
        }

        cout << endl;

    } while (choice != 0);

    cout << "Exiting Robot Assignment Module." << endl;
}


int main() {
    runRobotAssignmentModule();
    return 0;
}
