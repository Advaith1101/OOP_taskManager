#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Task {
    int id;
    string description;
    string status;
    int daysLeft;

public:
    Task(int taskId, string taskDesc, int initialDaysLeft)
        : id(taskId), description(taskDesc), status("Pending"), daysLeft(initialDaysLeft) {}

    void display() {
        cout << "ID: " << id << ", Desc: " << description << ", Status: " << status;

        if (status == "Pending") {
            if (daysLeft < 0) {
                cout << ", Due: OVERDUE (" << -daysLeft << " day(s) ago)";
            } else if (daysLeft == 0) {
                cout << ", Due: TODAY";
            } else {
                cout << ", Due in: " << daysLeft << " day(s)";
            }
        }
        cout << endl;
    }

    void markComplete() {
        status = "Completed";
    }

    void decrementDaysLeft() {
        daysLeft--;
    }

    int getId()  {
        return id;
    }
    string& getStatus()  {
        return status;
    }
    string& getDescription()  {
        return description;
    }
    int getDaysLeft() {
        return daysLeft;
    }

};


class TaskManager {
    vector<Task> tasks;
    int nextId = 1;

    void removeOldCompletedTasks() {
        int originalSize = tasks.size();
        int removedCount = 0;
        for (int i = originalSize - 1; i >= 0; --i) {
            if (tasks[i].getStatus() == "Completed" && (tasks[i].getDaysLeft() < 0)) {
                tasks.erase(tasks.begin() + i);
                removedCount++;
            }
        }

        if (removedCount > 0) {
            cout << "Cleaning up " << removedCount << " completed task(s) from yesterday." << endl;
        }
    }

public:
    void addTask(const string& description, int daysUntilDue) {
        tasks.emplace_back(nextId++, description, daysUntilDue);
        cout << "Got it! Added task: '" << description << "'" << endl;
    }

    void displayAllTasks() {
        cout << "\n--- Your Task List ---" << endl;
        if (tasks.empty()) {
            cout << "Looks like there are no tasks here yet!" << endl;
        } else {
            for(int i = 0; i < tasks.size(); ++i) {
                 tasks[i].display();
            }
        }
        cout << "----------------------" << endl;
    }

    void markTaskComplete(int taskId) {
        bool found = false;
        for (int i = 0; i < tasks.size(); ++i) {
             int currentId = tasks[i].getId();
            if (currentId == taskId) {
                 if (tasks[i].getStatus() == "Pending") {
                    tasks[i].markComplete();
                    cout << "Great! Task ID " << taskId << " ('" << tasks[i].getDescription() << "') marked as Completed." << endl;
                } else {
                     cout << "Heads up: Task ID " << taskId << " was already Completed." << endl;
                }
                found = true;
                break;
            }
        }
        if (!found) {
            cout << "Hmm, couldn't find Task ID " << taskId << "." << endl;
        }
    }

    void advanceDay() {
        cout << "\nAdvancing to the next day..." << endl;
        for (int i = 0; i < tasks.size(); ++i) {
             tasks[i].decrementDaysLeft();
        }
        cout << "Days left for all tasks have been updated." << endl;
        removeOldCompletedTasks();
    }

};


int main() {
    TaskManager taskManager;
    int choice;
    string description;
    int daysUntilDue;
    int taskIdToMark;

    cout << "Simple Task Management System (Using Day Counter)" << endl;

    do {
        cout << "\nMenu:\n";
        cout << "1. Add Task\n";
        cout << "2. Display All Tasks\n";
        cout << "3. Mark Task as Complete\n";
        cout << "4. Advance to Next Day\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";

        cin >> choice;
        string dummyLine;
        getline(cin, dummyLine);


        switch (choice) {
            case 1:
                cout << "Enter task description: ";
                getline(cin, description);

                cout << "Enter days until due (e.g., 0 for today, 1 for tomorrow): ";
                cin >> daysUntilDue;
                getline(cin, dummyLine);

                taskManager.addTask(description, daysUntilDue);
                break;

            case 2:
                taskManager.displayAllTasks();
                break;

            case 3:
                 cout << "Enter ID of task to mark as complete: ";
                 cin >> taskIdToMark;
                 getline(cin, dummyLine);
                 taskManager.markTaskComplete(taskIdToMark);
                 break;

            case 4:
                 taskManager.advanceDay();
                 break;

            case 5:
                cout << "Okay, closing the task manager. Goodbye!" << endl;
                break;

            default:
                cout << "Hmm, that's not a valid choice number (1-5). Please try again." << endl;
                break;
        }
    } while (choice != 5);

    return 0;
}
